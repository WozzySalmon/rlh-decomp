/* body_resolve_contact 0x1a49f0: byte for byte the original's (match_check.py: MATCH, 2026-12-23, since its vectors
 * sit in blocks of their own, the tests are helpers, and the flat push is worked out from the two places, and it is
 * built as C++).
 * Two bodies' contact this update. The pair is tested (flags, masks, owners, sphere, body_pair_push_vector); a side
 * with a contact callback only has it called, else both are moved apart by the penetration in proportion to the
 * other's mass (an immovable side keeps a slide direction instead). Flags below are inferred from the code and the
 * port's collision-research.md. */
#define BUILT_AS_CXX
#include "collision.h"
#include "attach.h"
#include "actor_kind.h"
#include "system.h"
#include "gameplay.h"

#define PUSHABLE_FLAG   0x10000000   /* actor flag: static / mass 999 (verified) */
#define CONTACT_ONLY    0x80000000   /* actor flag: only the contact callbacks run (verified) */
#define BODY_FLAGS_ANY  0xf0000000   /* actor flags a collider has one of (verified) */
#define STATIC_MASS     999.0f
#define MOVE_MIN        1e-6         /* double, verified */
#define SLIDE_UPDATES   10
#define TYPE_RIDER      102
#define TYPE_RIDER_TOO  103
#define TYPE_PROP_MOVER 25

/* Words of the Prop's record past the actor (verified use here, meaning open). */
#define PROP_MOVABLE(a)   ACTOR_FIELD(a, int, 0x184)
#define PROP_MOVABLE_BY_MOVER(a) ACTOR_FIELD(a, int, 0x188)
/* A vector as the original keeps one: 16 bytes, the last word unused (inferred: the frame's slots, the actor's fields). */
typedef struct { RwV3d v; float unused; } __attribute__((aligned(16))) PaddedVec;

static __inline__ void copy_vec3(RwV3d *dst, RwV3d *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static __inline__ void set_vec3(RwV3d *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static __inline__ void sub_vec3(RwV3d *dst, RwV3d *a, RwV3d *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    dst->x = x;
    dst->y = y;
    dst->z = z;
}

static __inline__ void add_vec3(RwV3d *dst, RwV3d *a, RwV3d *b)
{
    float x = a->x + b->x;
    float y = a->y + b->y;
    float z = a->z + b->z;

    dst->x = x;
    dst->y = y;
    dst->z = z;
}

static __inline__ void times_vec3(RwV3d *dst, RwV3d *v, float k)
{
    float x = k * v->x;
    float y = k * v->y;
    float z = k * v->z;

    dst->x = x;
    dst->y = y;
    dst->z = z;
}

static __inline__ void add_plain(RwV3d *d, RwV3d *v)
{
    d->x += v->x;
    d->y += v->y;
    d->z += v->z;
}

static __inline__ void take_plain(RwV3d *d, RwV3d *v)
{
    d->x -= v->x;
    d->y -= v->y;
    d->z -= v->z;
}

static __inline__ float dot_vec3(RwV3d *a, RwV3d *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

/* The distance between two points, each copied first. */
static __inline__ float point_distance(RwV3d *p, RwV3d *q)
{
    RwV3d a;
    RwV3d b;

    copy_vec3(&a, p);
    copy_vec3(&b, q);
    return vec3_distance_inline(&a, &b);
}

static __inline__ void scale_vec3(RwV3d *dst, RwV3d *v, float k)
{
    float x = v->x * k;
    float y = v->y * k;
    float z = v->z * k;

    dst->x = x;
    dst->y = y;
    dst->z = z;
}

typedef void (*ContactCb)(Actor *, Actor *);
#define CONTACT_CB(a)     ACTOR_FIELD(a, ContactCb, 0xc4)   /* the kind's contact callback (+0xc4; verified) */

/* Who an actor is attached to, 0 if nobody. */
static __inline__ Actor *holder_of(Actor *a)
{
    if (a->attach)
        return ((Attach *)a->attach)->parent;
    return 0;
}

/* Whether the two actors may touch at all: not the same, not hidden, both with a body, masks meeting, and neither
 * the other's owner or attached parent. */
static __inline__ int pair_allowed(Actor *a, Actor *b)
{
    if (a == b)
        return 0;
    if (a->flags & 1)
        return 0;
    if (b->flags & 1)
        return 0;
    if (!a->body)
        return 0;
    if (!b->body)
        return 0;
    if (!(a->field_100 & b->class_flags) && !(b->field_100 & a->class_flags))
        return 0;
    if ((a->flags & 0x100000) && a->owner == b)
        return 0;
    if ((b->flags & 0x100000) && b->owner == a)
        return 0;
    if ((a->flags & 0x100000) && holder_of(a) == b)
        return 0;
    if ((b->flags & 0x100000) && holder_of(b) == a)
        return 0;
    return 1;
}

static __inline__ int may_touch(Actor *a, Actor *b)
{
    int may = 0;

    if (pair_allowed(a, b) == 1 || a->type == TYPE_RIDER_TOO || b->type == TYPE_RIDER_TOO)
        may = 1;
    return may;
}

/* Turns the push flat, straight from one place to the other, when they stand level and within reach. */
static __inline__ void push_flat(RwV3d *from, float from_step, float from_reach, RwV3d *to, float to_step, float to_reach, RwV3d *way)
{
    float reach;
    float x;
    float z;
    float square;

    if (to->y <= from->y + from_step && from->y <= to->y + to_step) {
        x = to->x - from->x;
        reach = from_reach + to_reach;
        if (__builtin_fabsf(x) > reach)
            return;
        z = to->z - from->z;
        if (__builtin_fabsf(z) > reach)
            return;
        square = x * x + z * z;
        if (square > reach * reach || square < 1e-5f)
            return;
        square = vu0_sqrt(square);
        way->x = x / square;
        way->y = 0.0f;
        way->z = z / square;
    }
}

void body_resolve_contact(Body *a, Body *b)
{
    Actor *aa = a->actor;
    Actor *ba = b->actor;

    if (aa->type == TYPE_RIDER && ba->type == aa->type && may_touch(aa, ba)) {
        /* Two riders stacked one over the other: the upper is snapped to the ground (inferred). */
        PaddedVec pa;
        PaddedVec pb;
        float flat;
        float rise;

        copy_vec3(&pa.v, &a->pos);
        copy_vec3(&pb.v, &b->pos);
        flat = (pa.v.x - pb.v.x) * (pa.v.x - pb.v.x) + (pa.v.z - pb.v.z) * (pa.v.z - pb.v.z);
        rise = __builtin_fabsf(pa.v.y - pb.v.y);
        if (rise > 0.1f && flat < 1.0f && rise < 1.1f) {
            if (pa.v.y > pb.v.y)
                a->ground_snapped = 1;
            else
                b->ground_snapped = 1;
            return;
        }
    }
    if (!(aa->flags & ACTOR_MOVED) && !(ba->flags & ACTOR_MOVED))
        return;
    if (!(aa->flags & BODY_FLAGS_ANY))
        return;
    if (!(ba->flags & BODY_FLAGS_ANY))
        return;
    if (aa->flags & 9)
        return;
    if (ba->flags & 9)
        return;
    if (aa->kind == KIND_DOOR) {
        if (!(ba->class_flags & 0x87))
            return;
        if (!(aa->flags & ACTOR_MOVED))
            return;
    }
    if (ba->kind == KIND_DOOR) {
        if (!(aa->class_flags & 0x87))
            return;
        if (!(ba->flags & ACTOR_MOVED))
            return;
    }
    if (!may_touch(aa, ba))
        return;
    {
        PaddedVec way;               /* from b to a, then the way they are pushed apart */
        float depth;
        int mov_a;
        int mov_b;
        float square;

        {
            PaddedVec ca;
            PaddedVec cb;
            float reach;

            add_vec3(&ca.v, &a->frame->pos, &a->offset);
            add_vec3(&cb.v, &b->frame->pos, &b->offset);
            sub_vec3(&way.v, &ca.v, &cb.v);
            reach = a->travel_start + b->travel_start;
            square = dot_vec3(&way.v, &way.v);
            if (square > reach * reach)
                return;
        }
        if (!body_pair_push_vector(a, b, (float *)&way, &depth))
            return;
        if (aa->flags & PUSHABLE_FLAG)
            a->field_110 = STATIC_MASS;
        if (ba->flags & PUSHABLE_FLAG)
            b->field_110 = STATIC_MASS;
        {
            PaddedVec share;

            times_vec3(&share.v, &way.v, 1.0f / (a->field_110 + b->field_110) * depth);
            if ((aa->flags & CONTACT_ONLY) || (ba->flags & CONTACT_ONLY)) {
                if (CONTACT_CB(aa))
                    CONTACT_CB(aa)(aa, ba);
                if (CONTACT_CB(ba))
                    CONTACT_CB(ba)(ba, aa);
                return;
            }
            mov_a = 1;
            mov_b = 1;
            if (aa->kind == KIND_PLAYER) {
                actor_send_message(aa, ba, MSG_PLAYER_CONTACT, (int)&mov_a, 0);
            } else if (aa->flags & PUSHABLE_FLAG) {
                mov_a = 0;
            } else if (aa->kind == KIND_PROP) {
                int *prop = (int *)ACTOR_DATA(aa);

                if (!prop[7]) {
                    if (ba->type != TYPE_PROP_MOVER)
                        mov_a = 0;
                    else if (!prop[8])
                        mov_a = 0;
                }
            }
            /* B's chain, unlike A's, goes on to the flag test after the player's message. */
            if (ba->kind == KIND_PLAYER)
                actor_send_message(ba, aa, MSG_PLAYER_CONTACT, (int)&mov_b, 0);
            if (ba->flags & PUSHABLE_FLAG) {
                mov_b = 0;
            } else if (ba->kind == KIND_PROP) {
                int *prop = (int *)ACTOR_DATA(ba);

                if (!prop[7]) {
                    if (aa->type != TYPE_PROP_MOVER)
                        mov_b = 0;
                    else if (!prop[8])
                        mov_b = 0;
                }
            }
            if (!mov_a && !mov_b) {
                /* Neither can be pushed: each is put back by its share of the penetration, in proportion to how far it
                 * travelled. */
                PaddedVec push;
                float gone_a;

                times_vec3(&push.v, &way.v, depth);
                gone_a = point_distance(&a->start, &a->pos);
                if ((double)gone_a > MOVE_MIN) {
                    float gone_b = point_distance(&b->start, &b->pos);

                    if ((double)gone_b > MOVE_MIN) {
                        float part_a = gone_a / (gone_a + gone_b);
                        float part_b = gone_b / (gone_a + gone_b);

                        a->actor->flags |= ACTOR_MOVED;
                        b->actor->flags |= ACTOR_MOVED;
                        {
                            PaddedVec part;

                            times_vec3(&part.v, &push.v, part_a);
                            take_plain(&a->pos, &part.v);
                        }
                        {
                            PaddedVec part;

                            times_vec3(&part.v, &push.v, part_b);
                            add_plain(&b->pos, &part.v);
                        }
                        if (gone_a > gone_b)
                            actor_send_message(ba, aa, MSG_PUSHED, 0, 0);
                        else
                            actor_send_message(aa, ba, MSG_PUSHED, 0, 0);
                    } else {
                        /* Only A moved: it alone is put back; a creature next to a flagged mover is pushed along the
                         * floor, away from the other. */
                        if (aa->kind == KIND_CREATURE && ba->field_110 == 1) {
                            push_flat(&a->pos, a->step, aa->bounding_radius, &b->pos, b->step, ba->bounding_radius, &way.v);
                            {
                                PaddedVec part;

                                times_vec3(&part.v, &way.v, depth);
                                copy_vec3(&push.v, &part.v);
                            }
                        }
                        a->actor->flags |= ACTOR_MOVED;
                        take_plain(&a->pos, &push.v);
                        actor_send_message(ba, aa, MSG_PUSHED, 0, 0);
                    }
                } else {
                    /* A did not move: B is put back, away from A when A's record says so. */
                    if (ba->kind == KIND_CREATURE && aa->field_110 == 1) {
                        push_flat(&b->pos, b->step, vu0_sqrt(square - aa->bounding_radius * aa->bounding_radius), &a->pos, a->step,
                                  aa->bounding_radius, &way.v);
                        {
                            PaddedVec part;

                            times_vec3(&part.v, &way.v, depth);
                            copy_vec3(&push.v, &part.v);
                        }
                    }
                    b->actor->flags |= ACTOR_MOVED;
                    add_plain(&b->pos, &push.v);
                    actor_send_message(aa, ba, MSG_PUSHED, 0, 0);
                }
                return;
            }
            {
                /* At least one can be pushed: each side moves by the other's mass share. */
                PaddedVec push_a;
                PaddedVec push_b;

                times_vec3(&push_a.v, &share.v, -b->field_110);
                times_vec3(&push_b.v, &share.v, a->field_110);
                if (!mov_a) {
                    PaddedVec apart;
            
                    push_a.v.x = push_a.v.y = push_a.v.z = 0.0f;
                    sub_vec3(&apart.v, &a->pos, &b->pos);
                    copy_vec3(&a->slide, &apart.v);
                    a->slide_count = SLIDE_UPDATES;
                }
                if (a->slide_count > 0 && mov_b) {
                    float along = dot_vec3(&push_a.v, &a->slide);
            
                    if (along < 0.0f) {
                        PaddedVec part;
            
                        times_vec3(&part.v, &a->slide, along);
                        sub_vec3(&push_b.v, &push_b.v, &part.v);
                        if (!b->slide_count) {
                            copy_vec3(&b->slide, &a->slide);
                            b->slide_count = SLIDE_UPDATES;
                        }
                    }
                }
                if (!mov_b) {
                    PaddedVec apart;
            
                    push_b.v.x = push_b.v.y = push_b.v.z = 0.0f;
                    sub_vec3(&apart.v, &b->pos, &a->pos);
                    copy_vec3(&b->slide, &apart.v);
                    b->slide_count = SLIDE_UPDATES;
                }
                if (b->slide_count > 0 && mov_a) {
                    float along = dot_vec3(&push_b.v, &b->slide);
            
                    if (along < 0.0f) {
                        PaddedVec part;
            
                        times_vec3(&part.v, &b->slide, along);
                        sub_vec3(&push_a.v, &push_a.v, &part.v);
                        if (!a->slide_count) {
                            copy_vec3(&a->slide, &b->slide);
                            a->slide_count = SLIDE_UPDATES;
                        }
                    }
                }
            
                a->actor->flags |= ACTOR_MOVED;
                b->actor->flags |= ACTOR_MOVED;
                add_plain(&a->pos, &push_a.v);
                add_plain(&b->pos, &push_b.v);
            }
        }
    }
}

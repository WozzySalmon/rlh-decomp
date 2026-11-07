/* body_resolve_contact 0x1a49f0: two bodies' contact this update. The
 * pair is tested (flags, masks, owners, sphere, body_pair_push_vector); a
 * side with a contact callback only has it called, else both are moved
 * apart by the penetration in proportion to the other's mass (an
 * immovable side keeps a slide direction instead). Flags below are
 * inferred from the code and the port's collision-research.md. */
#include "collision.h"
#include "system.h"
#include "gameplay.h"

#define PUSHABLE_FLAG   0x10000000   /* actor flag: static / mass 999 (verified) */
#define CONTACT_ONLY    0x80000000   /* actor flag: only the contact callbacks run (verified) */
#define BODY_FLAGS_ANY  0xf0000000   /* actor flags a collider has one of (verified) */
#define STATIC_MASS     999.0f
#define MOVE_MIN        1e-6         /* double, verified */
#define SLIDE_UPDATES   10
#define KIND_PLAYER     5
#define KIND_DOOR       9
#define KIND_PROP       21
#define KIND_CREATURE   7
#define TYPE_RIDER      102
#define TYPE_RIDER_TOO  103
#define TYPE_PROP_MOVER 25
#define MSG_PLAYER_CONTACT 0x85
#define MSG_PUSHED      0x65

/* Words of the Prop's record past the actor (verified use here, meaning open). */
#define PROP_MOVABLE(a)   ACTOR_FIELD(a, int, 0x184)
#define PROP_MOVABLE_BY_MOVER(a) ACTOR_FIELD(a, int, 0x188)
typedef void (*ContactCb)(Actor *, Actor *);
#define CONTACT_CB(a)     ACTOR_FIELD(a, ContactCb, 0xc4)   /* the kind's contact callback (+0xc4; verified) */

int body_pair_push_vector(void *body_a, void *body_b, float *out_a, float *out_b);   /* 0x1a3f60 (as door.h) */

/* Whether the two actors may touch at all (the test the export inlines
 * twice): not the same, not hidden, both with a body, masks meeting, and
 * neither the other's owner / attached parent. Verified. */
static int pair_allowed(Actor *a, Actor *b)
{
    Actor *parent;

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
    if (a->flags & 0x100000) {
        parent = a->attach ? *(Actor **)((char *)a->attach + 0x10) : 0;
        if (parent == b)
            return 0;
    }
    if (b->flags & 0x100000) {
        parent = b->attach ? *(Actor **)((char *)b->attach + 0x10) : 0;
        if (parent == a)
            return 0;
        return 1;
    }
    return 1;
}

void body_resolve_contact(Body *a, Body *b)
{
    Actor *aa = a->actor, *ba = b->actor;
    int kind_a, kind_b, a_moved, ok;
    int mov_a, mov_b;
    float d[3], depth, unit[3], push_a[3], push_b[3];
    float dx, dy, dz, rsq, k, ma, mb, dist_a, dist_b, fa, fb, dot;
    RwV3d pa, pb;

    if (aa->type == TYPE_RIDER && ba->type == TYPE_RIDER && pair_allowed(aa, ba)) {
        /* Two riders stacked one over the other: the upper is snapped to the ground (inferred). */
        dx = a->pos.x - b->pos.x;
        dy = a->pos.y - b->pos.y;
        dz = a->pos.z - b->pos.z;
        dx = dx * dx;
        dy = dy < 0.0f ? -dy : dy;
        dz = dz * dz;
        if (0.1f < dy && dx + dz < 1.0f && dy < 1.1f) {
            if (b->pos.y < a->pos.y)
                a->ground_snapped = 1;
            else
                b->ground_snapped = 1;
            return;
        }
    }

    a_moved = aa->flags & ACTOR_MOVED;
    if (!a_moved && !(ba->flags & ACTOR_MOVED))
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
        if (!a_moved)
            return;
    }
    if (ba->kind == KIND_DOOR) {
        if (!(aa->class_flags & 0x87))
            return;
        if (!(ba->flags & ACTOR_MOVED))
            return;
    }
    ok = pair_allowed(aa, ba);
    if (!(ok == 1 || aa->type == TYPE_RIDER_TOO || ba->type == TYPE_RIDER_TOO))
        return;

    /* The bodies' centres (frame position + offset), their distance squared and the spheres. */
    pa.x = a->frame->pos.x + a->offset.x;
    pa.y = a->frame->pos.y + a->offset.y;
    pa.z = a->frame->pos.z + a->offset.z;
    pb.x = b->frame->pos.x + b->offset.x;
    pb.y = b->frame->pos.y + b->offset.y;
    pb.z = b->frame->pos.z + b->offset.z;
    d[0] = pa.x - pb.x;
    d[1] = pa.y - pb.y;
    d[2] = pa.z - pb.z;
    rsq = a->travel_start + b->travel_start;   /* bounding radii (+0x80; inferred) */
    rsq = rsq * rsq;
    dist_b = d[0] * d[0] + d[1] * d[1] + d[2] * d[2];   /* the squared distance; reused below */
    if (rsq < dist_b)
        return;
    if (!body_pair_push_vector(a, b, d, &depth))
        return;

    if (aa->flags & PUSHABLE_FLAG)
        a->field_110 = STATIC_MASS;    /* +0x110 is the mass (inferred) */
    if (ba->flags & PUSHABLE_FLAG)
        b->field_110 = STATIC_MASS;
    k = 1.0f / (a->field_110 + b->field_110);
    k = k * depth;
    unit[2] = k * d[2];
    unit[0] = k * d[0];
    unit[1] = k * d[1];

    if ((int)aa->flags < 0 || (ba->flags & CONTACT_ONLY)) {
        if (CONTACT_CB(aa))
            CONTACT_CB(aa)(aa, ba);
        if (CONTACT_CB(ba))
            CONTACT_CB(ba)(ba, aa);
        return;
    }

    mov_a = 1;
    mov_b = 1;
    if (aa->kind == KIND_PLAYER)
        actor_send_message(aa, ba, MSG_PLAYER_CONTACT, (int)&mov_a, 0);
    else if (aa->flags & PUSHABLE_FLAG)
        mov_a = 0;
    else if (aa->kind == KIND_PROP && PROP_MOVABLE(aa) == 0) {
        if (ba->type != TYPE_PROP_MOVER)
            mov_a = 0;
        else if (PROP_MOVABLE_BY_MOVER(aa) == 0)
            mov_a = 0;
    }
    /* B's chain, unlike A's, goes on to the flag test after the player's message (verified: no branch over it). */
    if (ba->kind == KIND_PLAYER)
        actor_send_message(ba, aa, MSG_PLAYER_CONTACT, (int)&mov_b, 0);
    if (ba->flags & PUSHABLE_FLAG)
        mov_b = 0;
    else if (ba->kind == KIND_PROP && PROP_MOVABLE(ba) == 0) {
        if (aa->type != TYPE_PROP_MOVER)
            mov_b = 0;
        else if (PROP_MOVABLE_BY_MOVER(ba) == 0)
            mov_b = 0;
    }

    if (!mov_a && !mov_b) {
        /* Neither can be pushed: each is put back by its share of the
         * penetration, in proportion to how far it travelled. */
        push_a[0] = depth * d[0];
        push_a[1] = depth * d[1];
        push_a[2] = depth * d[2];
        dist_a = vu0_distance(&a->start, &a->pos);
        if ((double)dist_a > MOVE_MIN) {
            dist_b = vu0_distance(&b->start, &b->pos);
            if ((double)dist_b > MOVE_MIN) {
                fa = dist_a / (dist_a + dist_b);
                fb = dist_b / (dist_a + dist_b);
                aa->flags |= ACTOR_MOVED;
                ba->flags |= ACTOR_MOVED;
                a->pos.x = a->pos.x - fa * push_a[0];
                a->pos.y -= fa * push_a[1];
                a->pos.z -= fa * push_a[2];
                b->pos.x = b->pos.x + fb * push_a[0];
                b->pos.y += fb * push_a[1];
                b->pos.z += fb * push_a[2];
                if (dist_b < dist_a)
                    actor_send_message(ba, aa, MSG_PUSHED, 0, 0);
                else
                    actor_send_message(aa, ba, MSG_PUSHED, 0, 0);
                return;
            }
            /* Only A moved: it alone is put back; a creature (kind 7) next to
             * a flagged mover is pushed along the floor, away from the other. */
            if (aa->kind == KIND_CREATURE && ba->field_110 == 1) {
                float ra = aa->bounding_radius, rb = ba->bounding_radius;
                float ex, ez, e2, rr;

                if (b->pos.y <= a->pos.y + a->step && a->pos.y <= b->pos.y + b->step) {
                    ex = b->pos.x - a->pos.x;
                    rr = ra + rb;
                    ez = b->pos.z - a->pos.z;
                    if (!(rr < (ex < 0.0f ? -ex : ex)) && !(rr < (ez < 0.0f ? -ez : ez))) {
                        e2 = ex * ex + ez * ez;
                        if (!(rr * rr < e2) && !(e2 < 1e-5f)) {
                            k = vu0_sqrt(e2);
                            d[1] = 0.0f;
                            d[2] = ez / k;
                            d[0] = ex / k;
                        }
                    }
                }
                push_a[0] = depth * d[0];
                push_a[1] = depth * d[1];
                push_a[2] = depth * d[2];
            }
            a->pos.x = a->pos.x - push_a[0];
            aa->flags |= ACTOR_MOVED;
            a->pos.y -= push_a[1];
            a->pos.z -= push_a[2];
            actor_send_message(ba, aa, MSG_PUSHED, 0, 0);
            return;
        }
        /* A did not move: B is put back, away from A when A's record says so (kind 7 and +0x110 == 1). */
        if (ba->kind == KIND_CREATURE && aa->field_110 == 1) {
            float ra = aa->bounding_radius;
            float root = vu0_sqrt(dist_b - ra * ra);
            float ex, ez, e2, rr;

            if (a->pos.y <= b->pos.y + b->step && b->pos.y <= a->pos.y + a->step) {
                rr = root + ra;
                ex = a->pos.x - b->pos.x;
                if (!(rr < (ex < 0.0f ? -ex : ex))) {
                    ez = a->pos.z - b->pos.z;
                    if (!(rr < (ez < 0.0f ? -ez : ez))) {
                        e2 = ex * ex + ez * ez;
                        if (!(rr * rr < e2) && !(e2 < 1e-5f)) {
                            k = vu0_sqrt(e2);
                            d[1] = 0.0f;
                            d[2] = ez / k;
                            d[0] = ex / k;
                        }
                    }
                }
            }
            push_a[0] = depth * d[0];
            push_a[1] = depth * d[1];
            push_a[2] = depth * d[2];
        }
        b->pos.x = b->pos.x + push_a[0];
        ba->flags |= ACTOR_MOVED;
        b->pos.y += push_a[1];
        b->pos.z += push_a[2];
        actor_send_message(aa, ba, MSG_PUSHED, 0, 0);
        return;
    }

    /* At least one can be pushed: each side moves by the other's mass share. */
    ma = a->field_110;
    mb = b->field_110;
    push_b[0] = ma * unit[0];
    push_b[1] = ma * unit[1];
    push_b[2] = ma * unit[2];
    push_a[2] = -mb * unit[2];
    push_a[0] = -mb * unit[0];
    push_a[1] = -mb * unit[1];

    if (!mov_a) {
        push_a[0] = 0.0f;
        push_a[2] = 0.0f;
        push_a[1] = 0.0f;
        a->slide.x = a->pos.x - b->pos.x;
        a->slide.y = a->pos.y - b->pos.y;
        a->slide_count = SLIDE_UPDATES;
        a->slide.z = a->pos.z - b->pos.z;
    }
    if (a->slide_count > 0 && mov_b) {
        dot = push_a[0] * a->slide.x + push_a[1] * a->slide.y + push_a[2] * a->slide.z;
        if (dot < 0.0f) {
            push_b[1] = push_b[1] - dot * a->slide.y;
            push_b[0] = push_b[0] - dot * a->slide.x;
            push_b[2] = push_b[2] - dot * a->slide.z;
            if (b->slide_count == 0) {
                b->slide.x = a->slide.x;
                b->slide_count = SLIDE_UPDATES;
                b->slide.y = a->slide.y;
                b->slide.z = a->slide.z;
            }
        }
    }
    if (!mov_b) {
        push_b[0] = 0.0f;
        push_b[2] = 0.0f;
        push_b[1] = 0.0f;
        b->slide.x = b->pos.x - a->pos.x;
        b->slide.y = b->pos.y - a->pos.y;
        b->slide_count = SLIDE_UPDATES;
        b->slide.z = b->pos.z - a->pos.z;
    }
    if (b->slide_count > 0 && mov_a) {
        dot = push_b[0] * b->slide.x + push_b[1] * b->slide.y + push_b[2] * b->slide.z;
        if (dot < 0.0f) {
            push_a[1] = push_a[1] - dot * b->slide.y;
            push_a[0] = push_a[0] - dot * b->slide.x;
            push_a[2] = push_a[2] - dot * b->slide.z;
            if (a->slide_count == 0) {
                a->slide.x = b->slide.x;
                a->slide_count = SLIDE_UPDATES;
                a->slide.y = b->slide.y;
                a->slide.z = b->slide.z;
            }
        }
    }
    a->pos.x = a->pos.x + push_a[0];
    aa->flags |= ACTOR_MOVED;
    a->pos.y += push_a[1];
    ba->flags |= ACTOR_MOVED;
    a->pos.z += push_a[2];
    b->pos.x = b->pos.x + push_b[0];
    b->pos.y += push_b[1];
    b->pos.z += push_b[2];
}

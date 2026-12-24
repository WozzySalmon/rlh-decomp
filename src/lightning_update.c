/* lightning_update 0x1d3820: byte for byte the original's (match_check.py: MATCH, 2026-12-23, since its points are
 * 16-byte vectors worked with whole-vector helpers, the copies go through one scratch vector, and the volume and
 * fade are its own data, and it is built as C++).
 * One update of a Lightning actor: turns the loop sound on and off with its two trigger flags, moves the lit window
 * along its path, and when the flicker phase passes 1 spawns a bolt for each lit path segment; with damage on, hits
 * and pushes off every actor a segment meets. */
#define BUILT_AS_CXX
#include "rlh.h"
OWN(0x410740, float lightning_sound_volume);
OWN(0x410744, float lightning_sound_fade);
#include "lightning.h"
#include "actor_kind.h"
#include "bolt.h"
#include "body.h"
#include "maths.h"
#include "path.h"
#include "platform.h"
#include "player.h"
#include "system.h"

/* A vector as the original keeps one: 16 bytes, the last word unused (inferred: the frame's slots, the actor's fields). */
typedef struct { RwV3d v; float unused; } __attribute__((aligned(16))) PaddedVec;

/* Where an actor is: the point it is attached at, else its own position. */
#define POSITION(a) ((a)->attach ? actor_target_position((a)->attach) : &(a)->pos)

static __inline__ void copy_vec3(RwV3d *dst, RwV3d *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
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

static __inline__ void sub_vec3(RwV3d *dst, RwV3d *a, RwV3d *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    dst->x = x;
    dst->y = y;
    dst->z = z;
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

static __inline__ void times_vec3(RwV3d *dst, RwV3d *v, float k)
{
    float x = k * v->x;
    float y = k * v->y;
    float z = k * v->z;

    dst->x = x;
    dst->y = y;
    dst->z = z;
}

static __inline__ void middle_vec3(RwV3d *dst, RwV3d *a, RwV3d *b)
{
    float x = (a->x + b->x) * 0.5f;
    float y = (a->y + b->y) * 0.5f;
    float z = (a->z + b->z) * 0.5f;

    dst->x = x;
    dst->y = y;
    dst->z = z;
}

static __inline__ void set_vec3(RwV3d *dst, float x, float y, float z)
{
    dst->x = x;
    dst->y = y;
    dst->z = z;
}

static __inline__ void load_vec3(RwV3d *dst, RwV3d *src)
{
    float x = src->x;
    float y = src->y;
    float z = src->z;

    dst->x = x;
    dst->y = y;
    dst->z = z;
}

static __inline__ void addi_vec3(RwV3d *dst, RwV3d *a, RwV3d *b)
{
    dst->x = a->x + b->x;
    dst->y = a->y + b->y;
    dst->z = a->z + b->z;
}

static __inline__ void halfi_vec3(RwV3d *dst, RwV3d *v, float k)
{
    dst->x = v->x * k;
    dst->y = v->y * k;
    dst->z = v->z * k;
}

static __inline__ void halfr_vec3(RwV3d *dst, RwV3d *v)
{
    dst->x = 0.5f * v->x;
    dst->y = 0.5f * v->y;
    dst->z = 0.5f * v->z;
}

static __inline__ void half_vec3(RwV3d *v)
{
    v->x *= 0.5f;
    v->y *= 0.5f;
    v->z *= 0.5f;
}

static __inline__ void half2_vec3(RwV3d *dst, RwV3d *v)
{
    float x = v->x * 0.5f;
    float y = v->y * 0.5f;
    float z = v->z * 0.5f;

    dst->x = x;
    dst->y = y;
    dst->z = z;
}

static __inline__ void accum_vec3(RwV3d *dst, RwV3d *v)
{
    dst->x += v->x;
    dst->y += v->y;
    dst->z += v->z;
}

static __inline__ void accuml_vec3(RwV3d *dst, RwV3d *v)
{
    float x = dst->x + v->x;
    float y = dst->y + v->y;
    float z = dst->z + v->z;

    dst->x = x;
    dst->y = y;
    dst->z = z;
}

/* Copies a point through the scratch vector t. */
#define SET_POINT(o, p, t) \
    { \
        (t) = (p); \
        (o) = (t); \
    }

/* Steps on whole vectors (macros: each one's do-while shows in the code's order). */
#define ADD_VECTORS(o, a, b) \
    do { \
        add_vec3(&(o), &(a), &(b)); \
    } while (0)
#define SCALE_VECTOR(o, v, k) \
    do { \
        scale_vec3(&(o), &(v), k); \
    } while (0)

void lightning_update(Actor *actor)
{
    BoltColour core __attribute__((aligned(16)));
    BoltColour edge __attribute__((aligned(16)));
    LightningData *d = (LightningData *)ACTOR_DATA(actor);
    int on = trigger_get(d->trigger_a) && trigger_get(d->trigger_b);
    int count;
    PathNode *node;
    PathNode *link;
    float head;                  /* the window, shifted down by one for each segment passed */
    float tail;

    if (on) {
        if (!d->was_on) {
            d->sound = actor_play_sound(0x1b7, actor, 0, lightning_sound_volume, 0.0f, 0);
            d->head = 0.0f;
        }
    } else if (d->was_on) {
        actor_sound_stop(d->sound, lightning_sound_fade);
        d->tail = 0.0f;
    }
    d->was_on = on;
    d->head += d->window_speed;
    d->phase += d->flicker_rate;
    d->tail += d->window_speed;
    if (d->head > 1000.0f && d->tail > 1000.0f) {
        d->head -= 500.0f;
        d->tail -= 500.0f;
    }
    count = 0;
    while (d->phase >= 1.0f) {
        d->phase -= 1.0f;
        count++;
    }
    core.rgba[3] = d->colour_a[0].value;
    core.rgba[2] = d->colour_a[1].value;
    core.rgba[1] = d->colour_a[2].value;
    core.rgba[0] = d->colour_a[3].value;
    edge.rgba[3] = d->colour_b[0].value;
    edge.rgba[2] = d->colour_b[1].value;
    edge.rgba[1] = d->colour_b[2].value;
    edge.rgba[0] = d->colour_b[3].value;
    if (d->path == -1)
        return;
    node = path_node_by_index(d->path);
    link = path_first_link(node, 0);
    head = d->head;
    tail = d->tail;
    while (link) {
        PaddedVec a;
        PaddedVec b;
        PaddedVec from;
        PaddedVec to;
        PaddedVec work;
        PathNode *prev;
        int draw = 1;
        int stop = 0;

        copy_vec3(&a.v, &node->pos);
        copy_vec3(&b.v, &link->pos);
        if (d->tail < d->head) {
            PaddedVec sum;
            PaddedVec step;
            PaddedVec way;
            PaddedVec way2;                  /* a slot of its own in the original */

            if (tail < 0.0f) {
                SET_POINT(from.v, a.v, work.v)
            } else if (tail < 1.0f) {
                sub_vec3(&way.v, &b.v, &a.v);
                times_vec3(&step.v, &way.v, tail);
                add_vec3(&sum.v, &step.v, &a.v);
                SET_POINT(from.v, sum.v, work.v)
            } else {
                draw = 0;
            }
            if (head < 0.0f) {
                stop = 1;
            } else if (head < 1.0f) {
                sub_vec3(&way2.v, &b.v, &a.v);
                times_vec3(&step.v, &way2.v, head);
                add_vec3(&sum.v, &step.v, &a.v);
                SET_POINT(to.v, sum.v, work.v)
            } else {
                SET_POINT(to.v, b.v, work.v)
            }
        } else if (head < 0.0f) {
            SET_POINT(to.v, b.v, work.v)
            if (tail < 0.0f) {
                SET_POINT(from.v, a.v, work.v)
            } else if (tail < 1.0f) {
                PaddedVec sum;
                PaddedVec step;
                PaddedVec way;

                sub_vec3(&way.v, &b.v, &a.v);
                times_vec3(&step.v, &way.v, tail);
                add_vec3(&sum.v, &step.v, &a.v);
                SET_POINT(from.v, sum.v, work.v)
            } else {
                draw = 0;
            }
        } else {
            SET_POINT(from.v, a.v, work.v)
            if (head < 1.0f) {
                PaddedVec sum;
                PaddedVec step;
                PaddedVec way;

                sub_vec3(&way.v, &b.v, &a.v);
                times_vec3(&step.v, &way.v, head);
                add_vec3(&sum.v, &step.v, &a.v);
                SET_POINT(to.v, sum.v, work.v)
            } else {
                SET_POINT(to.v, b.v, work.v)
            }
        }
        if (stop) {
            link = 0;
            draw = 0;
        } else {
            PathNode *next;

            prev = node;
            head -= 1.0f;
            tail -= 1.0f;
            node = link;
            next = path_first_link(node, prev);
            if (next == prev)
                next = 0;
            link = next;
        }
        if (draw) {
            int n;

            if (d->damage_on) {
                PaddedVec point;
                PaddedVec end;
                PaddedVec normal;
                PaddedVec unused;            /* never used: the original leaves its slot */
                PaddedVec start;
                Actor *hit;
                int reply;

                copy_vec3(&start.v, &from.v);
                {
                    PaddedVec t;

                    copy_vec3(&t.v, &to.v);
                    copy_vec3(&end.v, &t.v);
                }
                hit = 0;
                lightning_segment_hit(actor, &start.v, &end.v, &hit, &point.v, &normal.v);
                if (hit) {
                    int data[3] __attribute__((aligned(16)));

                    data[0] = (int)d->damage;
                    data[1] = 2;
                    data[2] = 0x446;
                    actor_send_message(hit, actor, MSG_IS_DOWN, (int)&reply, 0);
                    if (!reply && ((unsigned int)(hit->kind - KIND_PLAYER) < 2 || (hit->kind == KIND_CREATURE && hit->type != 0x29))) {
                        PaddedVec pos;
                        PaddedVec closest;
                        PaddedVec push;
                        float t;

                        actor_send_message(hit, actor, MSG_HIT, (int)data, 0);
                        copy_vec3(&pos.v, POSITION(hit));
                        t = segment_param_xz(&start.v, &end.v, &pos.v);
                        {
                            PaddedVec way;

                            sub_vec3(&way.v, &end.v, &start.v);
                            closest.v.x = start.v.x + t * way.v.x;
                            closest.v.y = pos.v.y;
                            closest.v.z = start.v.z + t * way.v.z;
                        }
                        sub_vec3(&push.v, &pos.v, &closest.v);
                        vec3_normalize_inline(&push.v);
                        scale_vec3(&push.v, &push.v, ((Body *)hit->body)->radius + 0.05f);
                        copy_vec3(&hit->last_pos, POSITION(actor));
                        hit->flags2 |= 0x40000;
                        {
                            PaddedVec put;

                            add_vec3(&put.v, &closest.v, &push.v);
                            copy_vec3(&pos.v, &put.v);
                        }
                        actor_set_body_position(hit, &pos.v);
                    }
                }
            }
            n = count;
            while (n--) {
                int h = bolt_spawn();

                bolt_set_endpoints(h, &from.v, &to.v);
                bolt_set_shape(h, d->shape);
                bolt_set_step_base(h, d->step_base);
                bolt_set_jitter(h, d->jitter);
                bolt_set_life(h, d->life / 30.0f);
                bolt_set_core_colour(h, &core);
                bolt_set_edge_colour(h, &edge);
                bolt_set_half_width(h, d->half_width);
            }
        } else {
            /* The middle of the lit part, worked out and never read. */
            float half = 0.5f;
            PaddedVec middle;

            ADD_VECTORS(work.v, from.v, to.v);
            SCALE_VECTOR(work.v, work.v, half);
            copy_vec3(&middle.v, &work.v);
        }
    }
}

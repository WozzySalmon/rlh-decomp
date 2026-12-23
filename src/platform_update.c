/* platform_update 0x1ce150: byte for byte the original's (match_check.py: MATCH, 2026-12-23, since the scratch union
 * is gone for scoped locals and inline helpers, with three 16-byte vectors, and it is built as C++, as the original
 * was: its two arms share stack slots).
 * One update of a platform (lift or turntable). While it has a target stop it moves (or
 * turns) one step, carrying along the actors standing on it (actors with flags2 bit 3 within its radius), and
 * starts the next segment or reports arrival (message 0x16); then it runs its raise / lower state from its trigger
 * flag. */
#define BUILT_AS_CXX
#include "platform.h"
#include "actor_kind.h"
#include "maths.h"
#include "player.h"
#include "spline.h"
#include "system.h"
#include "water.h"

OWN(0x410608, float platform_rider_lift);

/* A vector as the original keeps one: 16 bytes, the last word unused (inferred: its frame's slots and the actor's fields). */
typedef struct { RwV3d v; float unused; } PaddedVec;

static __inline__ void copy_vec3(RwV3d *dst, RwV3d *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static __inline__ void sub_vec3(RwV3d *dst, RwV3d *a, RwV3d *b)
{
    dst->x = a->x - b->x;
    dst->y = a->y - b->y;
    dst->z = a->z - b->z;
}

static __inline__ void scale_vec3(RwV3d *dst, RwV3d *v, float k)
{
    dst->x = k * v->x;
    dst->y = k * v->y;
    dst->z = k * v->z;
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

/* o = v x k, worked out in a vector of its own. */
static __inline__ void set_scaled(RwV3d *o, RwV3d *v, float k)
{
    RwV3d p;

    scale_vec3(&p, v, k);
    copy_vec3(o, &p);
}

void platform_update(Actor *actor)
{
    PlatformData *p = PLATFORM(actor);

    if (actor->flags & 2)
        platform_setup(actor);
    if (p->target_stop) {
        RwV3d move;

        if (!p->turntable) {
            PaddedVec cur;
            PaddedVec stop;
            PaddedVec delta;
            float step, limit;

            copy_vec3(&cur.v, actor->attach ? actor_target_position(actor->attach) : &actor->pos);
            platform_stop_position(&stop.v, p->target_stop);
            sub_vec3(&delta.v, &stop.v, &cur.v);
            step = p->speed * 0.033333335f / vec3_length_inline(&delta.v);
            limit = p->rate;
            if (p->remaining < limit)
                limit = p->remaining;
            if (1.0f <= step) {
                step = 1.0f;
                limit = p->remaining;
                p->current_stop = p->target_stop;
                if (p->previous_stop != p->target_stop) {
                    platform_route_to(p->previous_stop, actor);
                    platform_start_segment(actor, p->target_stop);
                } else {
                    p->moving = 0;
                    actor_sound_stop(p->sound_handle, 0.0f);
                    p->target_stop = 0;
                    p->previous_stop = 0;
                    actor_send_message(p->current_stop, actor, 0x16, 0, 0);
                }
            }
            set_scaled(&move, &delta.v, step);
            {
                ActorQuery query;
                Actor *other;

                actor_query_init_ret(&query, 0, &cur.v, actor->bounding_radius, 360.0f);
                actor_query_set_filter(&query, 0xa7);
                actor_query_set_options(&query, 1);
                while ((other = actor_query_iterate(&query)) != 0) {
                    if (other->flags2 & 8) {
                        RwV3d to;

                        add_vec3(&to, other->attach ? actor_target_position(other->attach) : &other->pos, &move);
                        if (other->kind == KIND_PLAYER)
                            to.y = cur.v.y + move.y + platform_rider_lift;
                        actor_set_body_position(other, &to);
                        actor_move_body(other, &to);
                    }
                }
            }
            {
                RwV3d to;

                add_vec3(&to, &cur.v, &move);
                actor_set_body_position(actor, &to);
            }
            p->remaining = p->remaining - limit;
        } else {
            RwV3d dir;
            RwMatrix m;
            RwV3d centre;
            ActorQuery query;
            Actor *destination;
            Actor *other;
            int arrived, idx, steps;

            if (fpu_abs(p->rate) < fpu_abs(p->remaining - p->target_angle)) {
                p->remaining = p->remaining + p->rate;
                arrived = 0;
            } else {
                p->remaining = p->target_angle;
                arrived = 1;
            }
            if (p->remaining < 0.0f)
                p->remaining = p->remaining + 360.0f;
            else if (360.0f < p->remaining)
                p->remaining = p->remaining - 360.0f;
            idx = (int)(p->remaining * 2048.0f / 360.0f) & TURN_MASK;
            dir.z = cos_table[idx];
            dir.y = 0.0f;
            dir.x = sin_table[idx];
            matrix_from_direction(&m, &dir);
            copy_vec3(&actor->right, &m.right);
            copy_vec3(&actor->up, &m.up);
            copy_vec3(&actor->forward, &m.at);
            copy_vec3(&centre, actor->attach ? actor_target_position(actor->attach) : &actor->pos);
            actor_query_init_ret(&query, 0, &centre, actor->bounding_radius, 360.0f);
            actor_query_set_filter(&query, 0xa7);
            actor_query_set_options(&query, 1);
            if (arrived) {
                destination = p->previous_stop;
                p->current_stop = p->target_stop;
                if (destination != p->target_stop) {
                    platform_route_to(destination, actor);
                    platform_start_segment(actor, p->target_stop);
                } else {
                    p->moving = 0;
                    p->target_stop = 0;
                    p->previous_stop = 0;
                    actor_send_message(destination, actor, 0x16, 0, 0);
                }
            }
            steps = (int)((0.0f < p->rate ? p->rate : p->rate + 360.0f) * 2048.0f / 360.0f);
            while ((other = actor_query_iterate(&query)) != 0) {
                if (other->flags2 & 8) {
                    RwV3d c;
                    RwV3d o;
                    RwV3d d;
                    RwV3d np;
                    float dist, angle_to;
                    int turned;

                    copy_vec3(&c, actor->attach ? actor_target_position(actor->attach) : &actor->pos);
                    copy_vec3(&o, other->attach ? actor_target_position(other->attach) : &other->pos);
                    sub_vec3(&d, &o, &c);
                    dist = vu0_sqrt(d.x * d.x + d.z * d.z);
                    angle_to = atan2f(d.z, d.x);
                    turned = (int)((angle_to - p->rate * 0.017453292f) * 2048.0f / 6.2831855f) & TURN_MASK;
                    d.x = dist * cos_table[turned];
                    d.z = dist * sin_table[turned];
                    add_vec3(&np, &c, &d);
                    actor_set_body_position(other, &np);
                    actor_move_body(other, &np);
                    actor_rotate_y(other, steps);
                }
            }
        }
        p->moving = p->target_stop != 0;
    }
    {
        int flag = trigger_get(p->trigger_flag);

        switch (p->state) {
        case 2:
            if (!flag)
                platform_lower(actor);
            break;
        case 1:
            if (actor_clip_done(actor)) {
                p->state = 2;
                trigger_set(p->done_flag, 1);
            }
            break;
        case 4:
            if (actor_clip_done(actor)) {
                p->state = 0;
                trigger_set(p->done_flag, 0);
            }
            break;
        case 0:
            if (flag)
                platform_raise(actor);
            break;
        }
    }
}

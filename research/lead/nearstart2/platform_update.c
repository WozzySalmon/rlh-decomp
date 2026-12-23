/* START FILE, not src/: platform_update 213 words off as C, 196 as C++ (ours 520 words, original 521; 2026-12-23; src/ is
 * 215 off). The first arm (to +0x244) is the original's. Left: the turntable arm, whose slots reuse the first arm's (C++
 * only, see brief.md), and its table reads. */
/* platform_update 0x1ce150: UNCHECKED (match_check.py: NO MATCH, 215 words differ, ours 520 words, original 521;
 * pos shares vp's register and steps takes s5, where the original keeps pos in s3 and steps in s4; several float
 * registers and one branch-likely still differ).
 * The forced match's notes: the rider loop parks other->attach in a local and uses plain c stores,
 * the rate-in-radians and 6.2831855f constants are pinned to $f3/$f5 so 2048.0f takes $f6, the np.y loads are
 * pinned to $f1/$f2 with two empty tied asms that hold the d.y load and the sum one slot each, and an empty asm
 * after steps = (int)turn starts the loop preheader on a new cycle so the cos base's lui issues before the np
 * address.
 * One update of a platform (lift or turntable). While it has a target stop it moves (or
 * turns) one step, carrying along the actors standing on it (actors with flags2 bit 3 within its radius), and
 * starts the next segment or reports arrival (message 0x16); then it runs its raise / lower state from its trigger
 * flag. */
#include "platform.h"
#include "actor_kind.h"
#include "maths.h"
#include "player.h"
#include "spline.h"
#include "system.h"
#include "water.h"

OWN(0x410608, float platform_rider_lift);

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
            RwV3d cur;
            RwV3d stop;
            RwV3d delta;
            float step, limit;

            copy_vec3(&cur, actor->attach ? actor_target_position(actor->attach) : &actor->pos);
            platform_stop_position(&stop, p->target_stop);
            sub_vec3(&delta, &stop, &cur);
            step = p->speed * 0.033333335f / vec3_length_inline(&delta);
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
            set_scaled(&move, &delta, step);
            {
                ActorQuery query;
                Actor *other;

                actor_query_init_ret(&query, 0, &cur, actor->bounding_radius, 360.0f);
                actor_query_set_filter(&query, 0xa7);
                actor_query_set_options(&query, 1);
                while ((other = actor_query_iterate(&query)) != 0) {
                    if (other->flags2 & 8) {
                        RwV3d to;

                        add_vec3(&to, other->attach ? actor_target_position(other->attach) : &other->pos, &move);
                        if (other->kind == KIND_PLAYER)
                            to.y = cur.y + move.y + platform_rider_lift;
                        actor_set_body_position(other, &to);
                        actor_move_body(other, &to);
                    }
                }
            }
            {
                RwV3d to;

                add_vec3(&to, &cur, &move);
                actor_set_body_position(actor, &to);
            }
            p->remaining = p->remaining - limit;
        } else {
            RwV3d dir;
            RwMatrix m;
            RwV3d centre;
            RwV3d c;
            RwV3d o;
            RwV3d d;
            RwV3d np;
            ActorQuery query;
            float angle, turn;
            int arrived;
            int idx;
            float *cos_base;
            float *sinp;
            RwV3d *at;
            Actor *destination;
            ActorQuery *tq;
            int steps;

            if (fpu_abs(p->rate) < fpu_abs(p->remaining - p->target_angle)) {
                p->remaining = p->remaining + p->rate;
                arrived = 0;
            } else {
                p->remaining = p->target_angle;
                arrived = 1;
            }
            angle = p->remaining;
            if (angle < 0.0f) {
                p->remaining = angle + 360.0f;
                angle = p->remaining;
            } else if (360.0f < angle) {
                p->remaining = angle - 360.0f;
                angle = p->remaining;
            }
            dir.y = 0.0f;
            idx = (int)((angle * 2048.0f) / 360.0f) & TURN_MASK;
            cos_base = cos_table;
            sinp = sin_table + idx;
            {
                float sx = *sinp;
                float cz = cos_base[idx];
                dir.x = sx;
                dir.z = cz;
            }
            matrix_from_direction(&m, &dir);
            copy_vec3(&actor->right, &m.right);
            copy_vec3(&actor->up, &m.up);
            copy_vec3(&actor->forward, &m.at);
            at = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
            centre.x = at->x;
            centre.y = at->y;
            centre.z = at->z;
            {
            Actor *other;
            tq = &query;
            actor_query_init_ret(tq, 0, &centre, actor->bounding_radius, 360.0f);
            actor_query_set_filter(tq, 0xa7);
            actor_query_set_options(tq, 1);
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
            if (0.0f < p->rate)
                turn = (p->rate * 2048.0f) / 360.0f;
            else
                turn = ((p->rate + 360.0f) * 2048.0f) / 360.0f;
            steps = (int)turn;
            while ((other = actor_query_iterate(tq)) != 0) {
                if (other->flags2 & 8) {
                    RwV3d *cp, *op;
                    float dist, a;
                    Actor *att;
                    float rider_rate;
                    float cx;
                    float cz;

                    cp = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
                    att = other->attach;
                    c.x = cp->x;
                    c.y = cp->y;
                    c.z = cp->z;
                    op = att ? actor_target_position(att) : &other->pos;
                    o.x = op->x;
                    o.y = op->y;
                    o.z = op->z;
                    d.x = o.x - c.x;
                    d.y = o.y - c.y;
                    d.z = o.z - c.z;
                    dist = vu0_sqrt(d.x * d.x + d.z * d.z);
                    a = atan2f(d.z, d.x);
                    {
                        float cy;
                        float dy;
                        cy = c.y;
                        dy = d.y;
                        np.y = cy + dy;
                    }
                    rider_rate = p->rate;
                    {
                        float rad = rider_rate * 0.017453292f;
                        float tau = 6.2831855f;
                        idx = (int)(((a - rad) * 2048.0f) / tau) & TURN_MASK;
                    }
                    d.x = dist * cos_table[idx];
                    d.z = dist * sin_table[idx];
                    cz = c.z;
                    cx = c.x;
                    np.z = cz + d.z;
                    np.x = cx + d.x;
                    actor_set_body_position(other, &np);
                    actor_move_body(other, &np);
                    actor_rotate_y(other, steps);
                }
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

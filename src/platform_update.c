/* platform_update 0x1ce150: one update of a platform (lift or turntable). While it has a target stop it moves (or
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

static float vu0_length3(float x, float y, float z)
{
    float v[4] __attribute__((aligned(16)));
    float r;

    v[0] = x; v[1] = y; v[2] = z; v[3] = 0.0f;
    __asm__ __volatile__(
        "lqc2 $vf5, 0(%1)\n\t"
        "vmul.xyz $vf4, $vf5, $vf5\n\t"
        "vaddy.x $vf4, $vf4, $vf4\n\t"
        "vaddz.x $vf4, $vf4, $vf4\n\t"
        "vsqrt Q, $vf4x\n\t"
        "vwaitq\n\t"
        "cfc2 $8, $vi22\n\t"
        "mtc1 $8, %0"
        : "=f"(r) : "r"(v), "m"(v) : "$8");
    return r;
}

void platform_update(Actor *actor)
{
    PlatformData *p = PLATFORM(actor);
    ActorQuery query;
    Actor *other;

    if (actor->flags & 2)
        platform_setup(actor);
    if (p->target_stop) {
        if (!p->turntable) {
            RwV3d *at, cur, stop, delta, move, pos;
            float step, limit, used;

            at = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
            cur.x = at->x;
            cur.y = at->y;
            cur.z = at->z;
            platform_stop_position(&stop, p->target_stop);
            delta.x = stop.x - cur.x;
            delta.y = stop.y - cur.y;
            delta.z = stop.z - cur.z;
            step = (p->speed * 0.033333335f) / vu0_length3(delta.x, delta.y, delta.z);
            used = p->remaining;
            limit = p->rate;
            if (used < limit)
                limit = used;
            if (1.0f <= step) {
                step = 1.0f;
                limit = used;
                p->current_stop = p->target_stop;
                if (p->previous_stop == p->target_stop) {
                    p->moving = 0;
                    actor_sound_stop(p->sound_handle, 0.0f);
                    p->target_stop = 0;
                    p->previous_stop = 0;
                    actor_send_message(p->current_stop, actor, 0x16, 0, 0);
                } else {
                    platform_route_to(p->previous_stop, actor);
                    platform_start_segment(actor, p->target_stop);
                }
            }
            move.x = step * delta.x;
            move.y = step * delta.y;
            move.z = step * delta.z;
            actor_query_init_ret(&query, 0, &cur, actor->bounding_radius, 360.0f);
            actor_query_set_filter(&query, 0xa7);
            actor_query_set_options(&query, 1);
            while ((other = actor_query_iterate(&query)) != 0) {
                if (other->flags2 & 8) {
                    RwV3d *op = other->attach ? actor_target_position(other->attach) : &other->pos;

                    pos.x = op->x + move.x;
                    pos.y = op->y + move.y;
                    pos.z = op->z + move.z;
                    if (other->kind == KIND_PLAYER)
                        pos.y = cur.y + move.y + platform_rider_lift;
                    actor_set_body_position(other, &pos);
                    actor_move_body(other, &pos);
                }
            }
            pos.x = cur.x + move.x;
            pos.y = cur.y + move.y;
            pos.z = cur.z + move.z;
            actor_set_body_position(actor, &pos);
            p->remaining = p->remaining - limit;
        } else {
            float angle, rate, turn;
            int arrived, idx, steps;
            RwV3d dir, centre;
            RwMatrix m;
            RwV3d *at;
            Actor *destination;

            if (fpu_abs(p->rate) < fpu_abs(p->remaining - p->target_angle)) {
                p->remaining = p->remaining + p->rate;
                arrived = 0;
            } else {
                p->remaining = p->target_angle;
                arrived = 1;
            }
            angle = p->remaining;
            if (angle < 0.0f) {
                angle = angle + 360.0f;
                p->remaining = angle;
            } else if (360.0f < angle) {
                angle = angle - 360.0f;
                p->remaining = angle;
            }
            dir.y = 0.0f;
            idx = (int)((angle * 2048.0f) / 360.0f) & TURN_MASK;
            dir.x = sin_table[idx];
            dir.z = cos_table[idx];
            matrix_from_direction(&m, &dir);
            *(RwV3d *)((char *)actor + 0x60) = m.right;
            *(RwV3d *)((char *)actor + 0x70) = m.up;
            *(RwV3d *)((char *)actor + 0x80) = m.at;
            at = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
            centre.x = at->x;
            centre.y = at->y;
            centre.z = at->z;
            actor_query_init_ret(&query, 0, &centre, actor->bounding_radius, 360.0f);
            actor_query_set_filter(&query, 0xa7);
            actor_query_set_options(&query, 1);
            destination = p->previous_stop;
            if (arrived) {
                p->current_stop = p->target_stop;
                if (destination == p->target_stop) {
                    p->moving = 0;
                    p->target_stop = 0;
                    p->previous_stop = 0;
                    actor_send_message(destination, actor, 0x16, 0, 0);
                } else {
                    platform_route_to(destination, actor);
                    platform_start_segment(actor, p->target_stop);
                }
            }
            rate = p->rate;
            if (0.0f < rate)
                turn = (rate * 2048.0f) / 360.0f;
            else
                turn = ((rate + 360.0f) * 2048.0f) / 360.0f;
            steps = (int)turn;
            while ((other = actor_query_iterate(&query)) != 0) {
                if (other->flags2 & 8) {
                    RwV3d c, o, d, np;
                    RwV3d *cp, *op;
                    float dist, a;

                    cp = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
                    c.x = cp->x;
                    c.y = cp->y;
                    c.z = cp->z;
                    op = other->attach ? actor_target_position(other->attach) : &other->pos;
                    o.x = op->x;
                    o.y = op->y;
                    o.z = op->z;
                    d.x = o.x - c.x;
                    d.y = o.y - c.y;
                    d.z = o.z - c.z;
                    dist = vu0_sqrt(d.x * d.x + d.z * d.z);
                    a = atan2f(d.z, d.x);
                    np.y = c.y + d.y;
                    idx = (int)(((a - p->rate * 0.017453292f) * 2048.0f) / 6.2831855f) & TURN_MASK;
                    np.x = c.x + dist * cos_table[idx];
                    np.z = c.z + dist * sin_table[idx];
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
        case 0:
            if (flag)
                platform_raise(actor);
            break;
        case 1:
            if (actor_clip_done(actor)) {
                p->state = 2;
                trigger_set(p->done_flag, 1);
            }
            break;
        case 2:
            if (!flag)
                platform_lower(actor);
            break;
        case 4:
            if (actor_clip_done(actor)) {
                p->state = 0;
                trigger_set(p->done_flag, 0);
            }
            break;
        }
    }
}

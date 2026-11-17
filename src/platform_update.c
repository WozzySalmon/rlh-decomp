/* platform_update 0x1ce150: byte for byte the original's (match_check.py: MATCH, 2026-11-17, since the rider loop parks other->attach in a local and uses plain c stores, the rate-in-radians and 6.2831855f constants are pinned to $f3/$f5 so 2048.0f takes $f6, the np.y loads are pinned to $f1/$f2 with two empty tied asms that hold the d.y load and the sum one slot each, and an empty asm after steps = (int)turn starts the loop preheader on a new cycle so the cos base's lui issues before the np address).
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

static __inline__ float vu0_length3(float *v)
{
    float r;

    __asm__ __volatile__(
        "lqc2 $vf5, 0(%1)\n\t"
        "vmul.xyz $vf4, $vf5, $vf5\n\t"
        "vaddy.x $vf4, $vf4, $vf4\n\t"
        "vaddz.x $vf4, $vf4, $vf4\n\t"
        "vsqrt Q, $vf4x\n\t"
        "vwaitq\n\t"
        "cfc2 $2, $vi22\n\t"
        "mtc1 $2, %0"
        : "=f"(r) : "r"(v), "m"(*v) : "$2");
    return r;
}

typedef struct { RwV3d v; float unused; } PaddedVec;

typedef union {
    struct {
        PaddedVec move, cur, stop, delta;
        float v[4] __attribute__((aligned(16)));
        ActorQuery query;
    } move_arm;
    struct {
        char unused[16];
        PaddedVec dir;
        RwMatrix m;
        PaddedVec centre, c, o, d, np;
        ActorQuery query;
    } turn_arm;
} PlatformScratch;

static __inline__ void platform_copy_v3(RwV3d *dst, RwV3d *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

void platform_update(Actor *actor)
{
    PlatformScratch u;
    PlatformData *p = PLATFORM(actor);

    if (actor->flags & 2)
        platform_setup(actor);
    if (p->target_stop) {
        if (!p->turntable) {
            RwV3d *at, *vp;
            int player_kind;
            register RwV3d *pos asm("$19");   /* nudge: the original keeps the move target in s3 */
            register ActorQuery *q asm("$20");   /* nudge: the original keeps the query base in s4 */
            float step, limit, used;

            q = q;

            at = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
            u.move_arm.cur.v.x = at->x;
            u.move_arm.cur.v.y = at->y;
            u.move_arm.cur.v.z = at->z;
            platform_stop_position(&u.move_arm.stop.v, p->target_stop);
            vp = (RwV3d *)u.move_arm.v;
            u.move_arm.delta.v.x = u.move_arm.stop.v.x - u.move_arm.cur.v.x;
            u.move_arm.delta.v.y = u.move_arm.stop.v.y - u.move_arm.cur.v.y;
            u.move_arm.delta.v.z = u.move_arm.stop.v.z - u.move_arm.cur.v.z;
            u.move_arm.v[0] = u.move_arm.delta.v.x; vp->y = u.move_arm.delta.v.y; vp->z = u.move_arm.delta.v.z;
            step = (p->speed * 0.033333335f) / vu0_length3(u.move_arm.v);
            used = p->remaining;
            limit = p->rate;
            if (used < limit)
                limit = used;
            if (1.0f <= step) {
                step = 1.0f;
                limit = used;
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
            u.move_arm.v[0] = step * u.move_arm.delta.v.x;
            u.move_arm.v[1] = step * u.move_arm.delta.v.y;
            u.move_arm.v[2] = step * u.move_arm.delta.v.z;
            u.move_arm.move.v.x = u.move_arm.v[0];
            u.move_arm.move.v.y = u.move_arm.v[1];
            u.move_arm.move.v.z = u.move_arm.v[2];
            player_kind = KIND_PLAYER;
            pos = (RwV3d *)u.move_arm.v;
            {
                Actor *other;

                q = &u.move_arm.query;
                actor_query_init_ret(q, 0, &u.move_arm.cur.v, actor->bounding_radius, 360.0f);
                actor_query_set_filter(q, 0xa7);
                actor_query_set_options(q, 1);
                while ((other = actor_query_iterate(q)) != 0) {
                    if (other->flags2 & 8) {
                        RwV3d *op;
                        float ox, oy;
                        register float oz asm("$f3") __attribute__((unused));
                        int kind;
                        if (other->attach)
                            op = actor_target_position(other->attach);
                        else
                            op = &other->pos;
                        ox = op->x; oy = op->y; oz = op->z;

                        kind = other->kind;
                        u.move_arm.v[0] = ox + u.move_arm.move.v.x;
                        u.move_arm.v[1] = oy + u.move_arm.move.v.y;
                        u.move_arm.v[2] = oz + u.move_arm.move.v.z;
                        if (kind == player_kind)
                            u.move_arm.v[1] = u.move_arm.cur.v.y + u.move_arm.move.v.y + platform_rider_lift;
                        actor_set_body_position(other, pos);
                        actor_move_body(other, pos);
                    }
                }
            }
            u.move_arm.v[0] = u.move_arm.cur.v.x + u.move_arm.move.v.x;
            u.move_arm.v[1] = u.move_arm.cur.v.y + u.move_arm.move.v.y;
            u.move_arm.v[2] = u.move_arm.cur.v.z + u.move_arm.move.v.z;
            actor_set_body_position(actor, (RwV3d *)u.move_arm.v);
            p->remaining = p->remaining - limit;
        } else {
            float angle, turn;
            int arrived;
            register int idx asm("$2"); /* nudge: table index is computed in v0 */
            register float *cos_base asm("$6"); /* nudge: cos table base stays in a2 */
            float *sinp;
            RwV3d *at;
            Actor *destination;
            ActorQuery *tq;
            register int steps asm("$20");        /* nudge: steps lives in s4 */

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
            u.turn_arm.dir.v.y = 0.0f;
            idx = (int)((angle * 2048.0f) / 360.0f) & TURN_MASK;
            cos_base = cos_table;
            sinp = sin_table + idx;
            asm("" : "=r"(sinp) : "0"(sinp)); /* nudge: sin entry address is built late */
            {
                register float sx asm("$f1") = *sinp;
                register float cz asm("$f0") = cos_base[idx];
                asm("" : "=f"(sx) : "0"(sx)); /* nudge: sin load before cos load */
                u.turn_arm.dir.v.x = sx;
                u.turn_arm.dir.v.z = cz;
            }
            matrix_from_direction(&u.turn_arm.m, &u.turn_arm.dir);
            platform_copy_v3((RwV3d *)((char *)actor + 0x60), &u.turn_arm.m.right);
            platform_copy_v3((RwV3d *)((char *)actor + 0x70), &u.turn_arm.m.up);
            platform_copy_v3((RwV3d *)((char *)actor + 0x80), &u.turn_arm.m.at);
            at = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
            u.turn_arm.centre.v.x = at->x;
            u.turn_arm.centre.v.y = at->y;
            u.turn_arm.centre.v.z = at->z;
            {
            Actor *other;
            tq = &u.turn_arm.query;
            actor_query_init_ret(tq, 0, &u.turn_arm.centre.v, actor->bounding_radius, 360.0f);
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
            asm volatile(""); /* nudge: the loop's preheader starts a new cycle */
            while ((other = actor_query_iterate(tq)) != 0) {
                if (other->flags2 & 8) {
                    RwV3d *cp, *op;
                    float dist, a;
                    Actor *att;
                    register float rider_rate asm("$f3"); /* nudge: rate is loaded into f3 after atan2f */
                    register float cx asm("$f4"); /* nudge: centre x/z land in f4/f3 */
                    register float cz asm("$f3");

                    cp = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
                    att = other->attach;
                    u.turn_arm.c.v.x = cp->x;
                    u.turn_arm.c.v.y = cp->y;
                    u.turn_arm.c.v.z = cp->z;
                    op = att ? actor_target_position(att) : &other->pos;
                    u.turn_arm.o.v.x = op->x;
                    u.turn_arm.o.v.y = op->y;
                    u.turn_arm.o.v.z = op->z;
                    u.turn_arm.d.v.x = u.turn_arm.o.v.x - u.turn_arm.c.v.x;
                    u.turn_arm.d.v.y = u.turn_arm.o.v.y - u.turn_arm.c.v.y;
                    u.turn_arm.d.v.z = u.turn_arm.o.v.z - u.turn_arm.c.v.z;
                    dist = vu0_sqrt(u.turn_arm.d.v.x * u.turn_arm.d.v.x + u.turn_arm.d.v.z * u.turn_arm.d.v.z);
                    a = atan2f(u.turn_arm.d.v.z, u.turn_arm.d.v.x);
                    {
                        register float cy asm("$f1"); /* nudge: c.y lands in f1 */
                        register float dy asm("$f2"); /* nudge: d.y lands in f2 */
                        cy = u.turn_arm.c.v.y;
                        dy = u.turn_arm.d.v.y;
                        asm("" : "=f"(dy) : "0"(dy), "f"(cy)); /* nudge: d.y's value waits for c.y */
                        asm("" : "=f"(cy) : "0"(cy)); /* nudge: the sum issues one slot later */
                        u.turn_arm.np.v.y = cy + dy;
                    }
                    rider_rate = p->rate;
                    {
                        register float rad asm("$f3") = rider_rate * 0.017453292f;
                        register float tau asm("$f5") = 6.2831855f;
                        idx = (int)(((a - rad) * 2048.0f) / tau) & TURN_MASK;
                    }
                    u.turn_arm.d.v.x = dist * cos_table[idx];
                    u.turn_arm.d.v.z = dist * sin_table[idx];
                    cz = u.turn_arm.c.v.z;
                    cx = u.turn_arm.c.v.x;
                    u.turn_arm.np.v.z = cz + u.turn_arm.d.v.z;
                    u.turn_arm.np.v.x = cx + u.turn_arm.d.v.x;
                    actor_set_body_position(other, &u.turn_arm.np);
                    actor_move_body(other, &u.turn_arm.np);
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

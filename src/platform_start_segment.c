/* platform_start_segment 0x1cdb80: UNCHECKED (match_check.py: NO MATCH, 18 words differ, ours 299 words, original
 * 299; both forward-axis copies load y before the x store where the original keeps the copy in order, with z in
 * f1, and the lift's two truncated floats take f0/f1 where the original has f2/f0. 2026-11-21: the VU0 length
 * written out at the call on a function-level aligned forward-axis local, the forward axis copied into that same
 * local afterwards (the original's frame: the length block and the copy share a slot), the y copy before the x
 * copy, and the turntable's rate as four plain assignments (124 -> 18)).
 * The forced match's notes: the original's stack slots, VU0 length and forward-copy
 * shapes, pinned float conversions and rate arms, and assigning d after the target guard reproduced all 299 words.
 * Sets the platform off toward its target stop (nothing when `target` is 0). A
 * lift (no turntable): remaining = the angle between the platform's forward axis and the stop's facing in table
 * steps (2048 a turn), rate = that per update over the travel time (distance / speed, in updates). A turntable:
 * remaining = its current heading in degrees, target_angle = the heading that turns it the way the stop's facing
 * differs from the current stop's, rate = the signed speed per update, the short way round. Then takes the height
 * of the last player (class bit 8, kind 5) within reach above the platform into platform_rider_lift. */
#include "platform.h"
#include "actor_kind.h"
#include "attach.h"
#include "player.h"
#include "system.h"

OWN(0x410608, float platform_rider_lift);

void platform_start_segment(Actor *platform, Actor *target)
{
    PlatformData *d;
    RwV3d here, stop, delta;
    RwV3d forward __attribute__((aligned(16)));
    RwV3d facing;
    RwV3d *p;
    float distance;

    if (!target)
        return;
    d = PLATFORM(platform);
    if (!d->turntable) {
        p = platform->attach ? actor_target_position(platform->attach) : &platform->pos;
        here.x = p->x;
        here.y = p->y;
        here.z = p->z;
        platform_stop_position(&stop, d->target_stop);
        delta.x = stop.x - here.x;
        delta.y = stop.y - here.y;
        delta.z = stop.z - here.z;
        {
            /* The length on VU0 (vmul, vaddy, vaddz, vsqrt) in the forward-axis local's 16-byte slot. */
            float *pa = (float *)&forward;

            pa[0] = delta.x;
            pa[1] = delta.y;
            pa[2] = delta.z;
            __asm__ __volatile__(
                "lqc2 $vf5, 0(%1)\n\t"
                "vmul.xyz $vf4, $vf5, $vf5\n\t"
                "vaddy.x $vf4, $vf4, $vf4\n\t"
                "vaddz.x $vf4, $vf4, $vf4\n\t"
                "vsqrt Q, $vf4x\n\t"
                "vwaitq\n\t"
                "cfc2 $2, $vi22\n\t"
                "mtc1 $2, %0"
                : "=f"(distance) : "r"(pa) : "memory");
        }
        {
            RwV3d *fw;
            float angle;

            float fx;
            float fy;
            float fz;
            float remain_f;
            float steps_f;
            float rate_f;

            if (platform->attach) {
                fw = (RwV3d *)((char *)path_point_position(platform->attach) + 0x20);
                fx = fw->x;
            } else {
                fw = &platform->forward;
                fx = fw->x;
            }
            forward.y = fw->y;
            forward.x = fx;
            forward.z = fw->z;
            platform_stop_facing(&facing, d->target_stop);
            angle = acosf(facing.x * forward.x + facing.y * forward.y + facing.z * forward.z);
            if (angle < 0.0f)
                angle = angle + 6.2831855f;
            remain_f = (float)(int)(angle * 2048.0f / 6.2831855f);
            steps_f = (float)(int)(distance / d->speed * 30.0f);
            d->remaining = remain_f;
            rate_f = (float)(int)(remain_f / steps_f);
            d->rate = rate_f;
        }
    } else {
        RwV3d *fw;
        float fx;
        float fy;
        float fz;
        float a_cur, a_next, a_now, diff, t;

        platform_stop_facing(&here, d->current_stop);
        platform_stop_facing(&stop, d->target_stop);
        if (platform->attach) {
            fw = (RwV3d *)((char *)path_point_position(platform->attach) + 0x20);
            fx = fw->x;
        } else {
            fw = &platform->forward;
            fx = fw->x;
        }
        delta.y = fw->y;
        delta.x = fx;
        delta.z = fw->z;
        {
        float deg = 57.295776f;
        float zero = 0.0f;

        a_cur = atan2f(here.x, here.z) * deg;
        if (a_cur < zero)
            a_cur = a_cur + 360.0f;
        a_next = atan2f(stop.x, stop.z) * deg;
        if (a_next < zero)
            a_next = a_next + 360.0f;
        a_now = atan2f(delta.x, delta.z) * deg;
        if (a_now < zero)
            a_now = a_now + 360.0f;
        d->remaining = a_now;
        t = (a_now + a_next) - a_cur;
        d->target_angle = t;
        if (t < zero)
            d->target_angle = t + 360.0f;
        else if (360.0f < t)
            d->target_angle = t - 360.0f;
        diff = __builtin_fabsf(d->target_angle - d->remaining);
        if (180.0f < diff) {
            if (d->remaining < d->target_angle)
                d->rate = -d->speed * 0.033333335f;
            else
                d->rate = d->speed * 0.033333335f;
        } else {
            if (d->target_angle < d->remaining)
                d->rate = -d->speed * 0.033333335f;
            else
                d->rate = d->speed * 0.033333335f;
        }
        }
    }
    p = platform->attach ? actor_target_position(platform->attach) : &platform->pos;
    here.x = p->x;
    here.y = p->y;
    here.z = p->z;
    {
        ActorQuery query;
        Actor *found;

        actor_query_init_ret(&query, 0, &here, platform->bounding_radius, 360.0f);
        actor_query_set_filter(&query, 0xa7);
        actor_query_set_options(&query, 1);
        while ((found = actor_query_iterate(&query)) != 0) {
            if ((found->flags2 & 8) && found->kind == KIND_PLAYER) {
                RwV3d *op = found->attach ? actor_target_position(found->attach) : &found->pos;

                platform_rider_lift = op->y - here.y;
            }
        }
    }
}

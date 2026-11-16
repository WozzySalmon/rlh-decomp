/* platform_start_segment 0x1cdb80: sets the platform off toward its target stop (nothing when `target` is 0). A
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

void platform_start_segment(Actor *platform, Actor *target)
{
    PlatformData *d = PLATFORM(platform);
    ActorQuery query;
    RwV3d here, stop, delta, forward, facing, *fw;
    RwV3d *p;
    Actor *found;
    float distance, angle;

    if (!target)
        return;
    if (!d->turntable) {
        p = platform->attach ? actor_target_position(platform->attach) : &platform->pos;
        here.x = p->x;
        here.y = p->y;
        here.z = p->z;
        platform_stop_position(&stop, d->target_stop);
        delta.x = stop.x - here.x;
        delta.y = stop.y - here.y;
        delta.z = stop.z - here.z;
        distance = vu0_vec3_length(&delta);
        fw = platform->attach ? (RwV3d *)((char *)path_point_position(platform->attach) + 0x20) : &platform->forward;
        forward.x = fw->x;
        forward.y = fw->y;
        forward.z = fw->z;
        platform_stop_facing(&facing, d->target_stop);
        angle = acosf(facing.x * forward.x + facing.y * forward.y + facing.z * forward.z);
        if (angle < 0.0f)
            angle = angle + 6.2831855f;
        d->remaining = (float)(int)(angle * 2048.0f / 6.2831855f);
        d->rate = (float)(int)(d->remaining / (float)(int)(distance / d->speed * 30.0f));
    } else {
        RwV3d cur, nxt;
        float a_cur, a_next, a_now, diff, t, rate;

        platform_stop_facing(&cur, d->current_stop);
        platform_stop_facing(&nxt, d->target_stop);
        fw = platform->attach ? (RwV3d *)((char *)path_point_position(platform->attach) + 0x20) : &platform->forward;
        forward.x = fw->x;
        forward.y = fw->y;
        forward.z = fw->z;
        a_cur = atan2f(cur.x, cur.z) * 57.295776f;
        if (a_cur < 0.0f)
            a_cur = a_cur + 360.0f;
        a_next = atan2f(nxt.x, nxt.z) * 57.295776f;
        if (a_next < 0.0f)
            a_next = a_next + 360.0f;
        a_now = atan2f(forward.x, forward.z) * 57.295776f;
        if (a_now < 0.0f)
            a_now = a_now + 360.0f;
        d->remaining = a_now;
        t = (a_now + a_next) - a_cur;
        d->target_angle = t;
        if (t < 0.0f)
            d->target_angle = t + 360.0f;
        else if (360.0f < t)
            d->target_angle = t - 360.0f;
        diff = d->target_angle - d->remaining;
        if (diff < 0.0f)
            diff = -diff;
        if (180.0f < diff) {
            rate = d->speed;
            if (d->remaining < d->target_angle)
                rate = -rate;
        } else {
            rate = d->speed;
            if (d->target_angle < d->remaining)
                rate = -rate;
        }
        d->rate = rate * 0.033333335f;
    }
    p = platform->attach ? actor_target_position(platform->attach) : &platform->pos;
    here.x = p->x;
    here.y = p->y;
    here.z = p->z;
    actor_query_init_ret(&query, 0, &here, platform->bounding_radius, 360.0f);
    actor_query_set_filter(&query, 0xa7);
    actor_query_set_options(&query, 1);
    while ((found = actor_query_iterate(&query)) != 0) {
        if ((found->flags2 & 8) && found->kind == KIND_PLAYER) {
            float y = found->attach ? actor_target_position(found->attach)->y : found->pos.y;

            platform_rider_lift = y - here.y;
        }
    }
}

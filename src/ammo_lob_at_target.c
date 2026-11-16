/* ammo_lob_at_target 0x14e830: sets the velocity of a lobbed shot (flag 1) so it lands on `target`.
 * The target answers message 0x7e with its aim point. With a target level with the shot (within 1)
 * a flag 8 shot flies at 45 degrees, its speed cut to sqrt(distance x 9.8) when that is lower;
 * otherwise the angle is the record's (f4c, degrees) and, when the distance asks for less than
 * the speed allows, the low arc asin(distance x 9.8 / speed^2) / 2. A target at another height
 * gets its speed from ammo_ballistic_speed (stored in the record). The velocity is the speed
 * split by that angle over the horizontal direction to the target (verified). */
#include "ammo.h"
#include "attach.h"
#include "maths.h"
#include "system.h"

void ammo_lob_at_target(Actor *actor, Actor *target)
{
    AmmoRecord *r = &((Ammo *)actor)->r;
    RwV3d aim;
    RwV3d *p;
    RwV3d delta, dir, zero;
    float height, dist, inv, angle, speed;
    int idx;

    actor_send_message(target, actor, MSG_AIM_POINT, (int)&aim, 0);
    p = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
    delta.x = aim.x - p->x;
    delta.y = p->y - p->y;
    delta.z = aim.z - p->z;
    height = p->y - aim.y;
    zero.x = zero.y = zero.z = 0.0f;
    dist = vu0_distance(&zero, &delta);
    inv = 1.0f / dist;
    dir.x = inv * delta.x;
    dir.y = inv * delta.y;
    dir.z = inv * delta.z;

    if (fabsf(height) < 1.0f) {
        if (!(r->flags & 8)) {
            float ratio;

            angle = r->f4c * 0.017453292f;
            speed = r->speed;
            ratio = dist * 9.8f / (speed * speed);
            idx = (int)((angle + angle) * 2048.0f / 6.2831855f) & 0x7ff;
            if (ratio < sin_table[idx]) {
                angle = asinf(ratio) * 0.5f;
                speed = r->speed;
            }
        } else {
            float reach = vu0_sqrt(dist * 9.8f);

            angle = 0.7853982f;
            speed = r->speed;
            if (reach < speed) {
                r->speed = reach;
                speed = reach;
            }
        }
    } else {
        speed = ammo_ballistic_speed(r->speed, dist, r->f4c, height);
        r->speed = speed;
        angle = r->f4c * 0.017453292f;
    }
    idx = (int)(angle * 2048.0f / 6.2831855f) & 0x7ff;
    r->velocity.y = sin_table[idx] * speed;
    r->velocity.z = cos_table[idx] * speed * dir.z;
    r->velocity.x = cos_table[idx] * speed * dir.x;
}

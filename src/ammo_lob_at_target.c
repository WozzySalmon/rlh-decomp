/* ammo_lob_at_target 0x14e830: byte for byte the original's (match_check.py: MATCH, 2026-11-17, moving the delta.z store after the vec.z store keeps the $f3 register live past that store, so the vec.y and vec.z stores come out in the original order).
 * Sets the velocity of a lobbed shot (flag 1) so it lands on `target`.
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

static __inline__ float vu0_aligned_length(float *v)
{
    float r;
    int t;

    __asm__ __volatile__(
        "lqc2 $vf5, 0(%1)\n\t"
        "vmul.xyz $vf4, $vf5, $vf5\n\t"
        "vaddy.x $vf4, $vf4, $vf4\n\t"
        "vaddz.x $vf4, $vf4, $vf4\n\t"
        "vsqrt Q, $vf4x\n\t"
        "vwaitq\n\t"
        "cfc2 %1, $vi22\n\t"
        "mtc1 %1, %0"
        : "=f"(r), "=r"(t) : "1"(v) : "memory");
    return r;
}

void ammo_lob_at_target(Actor *actor, Actor *target)
{
    AmmoRecord *r = &((Ammo *)actor)->r;
    RwV3d dir, aim, pos, delta;
    RwV3d vec __attribute__((aligned(16)));
    RwV3d *forward, *p;
    float height, dist, inv, angle, speed, ratio, reach, dy, grav;
    register int idx asm("$2");
    register float pc asm("$f1"); /* nudge: p->x and p->z in $f1 as the original */
    register float ax asm("$f2");
    register float ay asm("$f4"); /* nudge: aim.y in $f4 as the original */
    register float dx asm("$f2"); /* nudge: delta.x in $f2 as the original */
    register float dz asm("$f3"); /* nudge: keep delta.z in $f3 as the original */

    if (actor->attach) {
        register float fx asm("$f1"); /* nudge: x in $f1 as the original */

        forward = &path_point_position(actor->attach)->at;
        fx = forward->x;
        dir.x = fx;
    } else {
        register float fx asm("$f1"); /* nudge: x in $f1 as the original */

        forward = &actor->forward;
        fx = forward->x;
        dir.x = fx;
    }
    dir.y = forward->y;
    dir.z = forward->z;
    asm volatile("" : "=r"(forward));
    actor_send_message(target, actor, 0x7e, (int)&aim, 0);
    p = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
    pc = p->x; pos.x = pc; pos.y = p->y;
    ax = aim.x; dx = ax - pc;
    pc = p->z;
    vec.x = dx;
    pos.z = pc;
    dy = pos.y - pos.y;
    ay = aim.y;
    height = pos.y - ay;
    dz = aim.z - pc;
    aim.y = pos.y; /* the original stores this dead value */
    /* nudge: the later delta.z store keeps $f3 live past vec.z, so the two stores issue in the original order */
    vec.y = dy; vec.z = dz; delta.z = dz; delta.x = dx; delta.y = dy;

    {
        register float *pa asm("$2");

        pa = (float *)&vec;
        *(volatile float *)pa = delta.x;
        pa[1] = dy; pa[2] = delta.z;
        dist = vu0_aligned_length(pa);
    }
    inv = 1.0f / dist;
    {
        register float dx0 asm("$f2"); /* nudge: delta.x in $f2 */
        register float dz0 asm("$f1"); /* nudge: delta.z in $f1 */
        register float dy0 asm("$f5"); /* nudge: delta.y in $f5 */
        float vz, vx, vy;

        dx0 = delta.x;
        dz0 = delta.z;
        asm("" : "=f"(dz0) : "0"(dz0), "f"(dx0)); /* nudge: x load before z */
        dy0 = delta.y;
        vz = inv * dz0;
        vx = inv * dx0;
        vy = inv * dy0;
        *(volatile float *)&dir.z = vz;
        *(volatile float *)&dir.x = vx;
        *(volatile float *)&dir.y = vy;
        *(volatile float *)&vec.x = vx;
        *(volatile float *)&vec.y = vy;
        vec.z = vz;
    }

    {
        register float ah asm("$f4"); /* nudge: |height| in $f4 */

        ah = __builtin_fabsf(height);
        if (ah < 1.0f) {
        if (r->flags & 8) {
            angle = 0.7853982f;
            reach = vu0_sqrt(dist * 9.8f);
            speed = r->speed;
            if (reach < speed) {
                r->speed = reach;
                speed = reach;
            }
        } else {
            angle = r->f4c * 0.017453292f;
            grav = 9.8f;
            asm("" : "=f"(grav) : "0"(grav)); /* nudge: build 9.8 before the speed load */
            speed = r->speed;
            ratio = dist * grav / (speed * speed);
            idx = (int)((angle + angle) * 2048.0f / 6.2831855f) & 0x7ff;
            if (ratio < sin_table[idx]) {
                angle = asinf(ratio) * 0.5f;
                speed = r->speed;
            }
        }
    } else {
        register float k2 asm("$f2"); /* nudge: degrees constant in $f2 */
        register float deg asm("$f1"); /* nudge: f4c in $f1 */
        register float raw asm("$f0"); /* nudge: keep the call result in $f0 for the store */

        raw = ammo_ballistic_speed(r->speed, dist, r->f4c, height);
        r->speed = raw;
        deg = r->f4c;
        asm("" : "=f"(deg) : "0"(deg)); /* nudge: load before the speed copy */
        k2 = 0.017453292f;
        angle = deg * k2;
        speed = raw;
        }
    }
    idx = (int)(angle * 2048.0f / 6.2831855f) & 0x7ff;
    {
        float s = sin_table[idx] * speed;
        float c = cos_table[idx] * speed;

        r->velocity.y = s;
        r->velocity.x = c * dir.x;
        r->velocity.z = c * dir.z;
    }
}

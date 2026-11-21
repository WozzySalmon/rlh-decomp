/* ammo_lob_at_target 0x14e830: UNCHECKED (match_check.py: NO MATCH, 58 words differ, ours 192 words, original 192;
 * the facing read keeps x in $f0 where the original has $f1; after it the delta, aim and stack floats take other
 * registers, and the table-base registers shift; the vector blocks keep the original's store order through two
 * pointer spellings).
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
    int idx;
    float pc;
    float ax;
    float ay;
    float dx;
    float dz;

    if (actor->attach) {
        float fx;

        forward = &path_point_position(actor->attach)->at;
        fx = forward->x;
        dir.x = fx;
    } else {
        float fx;

        forward = &actor->forward;
        fx = forward->x;
        dir.x = fx;
    }
    dir.y = forward->y;
    dir.z = forward->z;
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
    vec.y = dy; vec.z = dz; delta.z = dz; delta.x = dx; delta.y = dy;

    /* The aligned block is filled through a vector pointer; the later copy back goes through a float pointer.
       The two spellings keep the stores and the VU0 load in the original's order. */
    {
        RwV3d *pv = &vec;

        pv->x = delta.x;
        pv->y = dy; pv->z = delta.z;
        dist = vu0_aligned_length((float *)&vec);
    }
    inv = 1.0f / dist;
    {
        float dx0;
        float dz0;
        float *pvec;
        float dy0;
        float vz, vx, vy;

        dx0 = delta.x;
        dz0 = delta.z;
        dy0 = delta.y;
        vz = inv * dz0;
        vx = inv * dx0;
        vy = inv * dy0;
        pvec = (float *)&vec;
        pvec[0] = vx; pvec[1] = vy; pvec[2] = vz;
        dir.z = vz; dir.x = vx; dir.y = vy;
    }

    {
        float ah;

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
            speed = r->speed;
            ratio = dist * grav / (speed * speed);
            idx = (int)((angle + angle) * 2048.0f / 6.2831855f) & 0x7ff;
            if (ratio < sin_table[idx]) {
                angle = asinf(ratio) * 0.5f;
                speed = r->speed;
            }
        }
    } else {
        float k2;
        float deg;
        float raw;

        raw = ammo_ballistic_speed(r->speed, dist, r->f4c, height);
        r->speed = raw;
        deg = r->f4c;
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

/* actor_step_toward_point 0x198b50: UNCHECKED (match_check.py: NO MATCH, 50 words differ, ours 60 words, original 64; the original computes z of the difference first, keeps one pointer to the vector for the VU0 access and the velocity stores, and ours schedules the loads and stores differently). sets the actor's per-update movement (velocity, +0xf0) to speed along the unit
 * direction from the actor (or its attachment's position) to the point (verified shape; role inferred). */
#include "npc.h"
#include "path.h"

static __inline__ void normalize_vu0(float v[4])
{
    __asm__ __volatile__(
        "lqc2 $vf5, %0\n\t"
        "vmul.xyz $vf4, $vf5, $vf5\n\t"
        "vaddy.x $vf4, $vf4, $vf4\n\t"
        "vaddz.x $vf4, $vf4, $vf4\n\t"
        "vrsqrt Q, $vf0w, $vf4x\n\t"
        "vwaitq\n\t"
        "vmulq.xyz $vf5, $vf5, Q\n\t"
        "vnop\n\t"
        "sqc2 $vf5, %0"
        : "+m"(*(float (*)[4])v));
}

void actor_step_toward_point(Actor *actor, RwV3d *point, float speed)
{
    RwV3d d;
    RwV3d *me;
    float v[4] __attribute__((aligned(16)));

    me = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
    d.x = point->x - me->x;
    d.y = point->y - me->y;
    d.z = point->z - me->z;
    v[0] = d.x;
    v[1] = d.y;
    v[2] = d.z;
    normalize_vu0(v);
    d.x = v[0];
    d.y = v[1];
    d.z = v[2];
    v[0] = speed * d.x;
    v[1] = speed * d.y;
    v[2] = speed * d.z;
    actor->velocity.x = v[0];
    actor->velocity.y = v[1];
    actor->velocity.z = v[2];
}

/* prop_start_turn 0x12d2b8: byte for byte the original's (match_check.py: MATCH, 2026-12-23, since the facing vector
 * is copied whole by an inline helper in both arms of the attach test (GCC merges the y and z tails, and x lands in
 * $f1)).
 * Starts a prop turning to face a heading. The prop's heading now is atan2(x, z) of its flat forward axis in degrees
 * (0 to 360); the target is wrapped to 0..360 and the turn goes the short way round (when they are 180 or more apart
 * the current heading is shifted by 360 so the end angle is on the right side). Stores the target (turn_target), the
 * signed rate (turn_rate, the magnitude at least 1) and the angle to turn from (turn_angle), and sets turning. The
 * flat direction is normalised on VU0 through a 16-byte local. */
#include "gameplay.h"
#include "attach.h"
#include "camera_actor.h"
#include "system.h"

/* The unit vector of *v on VU0, as camera_vu0_normalize does. The 16-byte local filled through a float pointer
 * gives the block pointer v0, as in npc_distance_at_least; the fourth word is left unwritten, as the original
 * does. */
static __inline__ void prop_vu0_normalize(RwV3d *v)
{
    u_long128 t;
    float *pa;

    pa = (float *)&t;
    pa[0] = v->x;
    pa[1] = v->y;
    pa[2] = v->z;
    __asm__ __volatile__(
        "lqc2 $vf5, 0(%0)\n\t"
        "vmul.xyz $vf4, $vf5, $vf5\n\t"
        "vaddy.x $vf4, $vf4, $vf4\n\t"
        "vaddz.x $vf4, $vf4, $vf4\n\t"
        "vrsqrt Q, $vf0w, $vf4x\n\t"
        "vwaitq\n\t"
        "vmulq.xyz $vf5, $vf5, Q\n\t"
        "vnop\n\t"
        "sqc2 $vf5, 0(%0)\n\t"
        : : "r"(pa) : "memory");
    v->x = pa[0]; v->y = pa[1]; v->z = pa[2];
}

static __inline__ void copy_vec3(RwV3d *dst, RwV3d *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

void prop_start_turn(Actor *actor, float target, float rate)
{
    PropData *p = (PropData *)(ACTOR_DATA(actor));
    RwV3d dir;
    float angle;

    if (actor->attach)
        copy_vec3(&dir, &((RwMatrix *)path_point_position(actor->attach))->at);
    else
        copy_vec3(&dir, &actor->forward);
    dir.y = 0.0f;
    prop_vu0_normalize(&dir);
    angle = (float)atan2((double)dir.x, (double)dir.z) * 57.295776f; /* constant is the original's 0x42652ee0 (verified) */
    if (angle < 0.0f)
        angle += 360.0f;
    rate = __builtin_fabsf(rate);
    if (rate < 1.0f)
        rate = 1.0f;
    while (target < 0.0f)
        target += 360.0f;
    while (360.0f < target)
        target -= 360.0f;
    {
        float diff = target - angle;

        diff = __builtin_fabsf(diff);
        if (diff < 180.0f) {
            if (angle < target)
                p->turn_rate = rate;
            else
                p->turn_rate = -rate;
        } else if (angle < target) {
            p->turn_rate = -rate;
            angle += 360.0f;
        } else {
            p->turn_rate = rate;
            angle -= 360.0f;
        }
    }
    p->turn_target = target;
    p->turning = 1;
    p->turn_angle = angle;
}

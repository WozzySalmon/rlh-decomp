/* prop_start_turn 0x12d2b8: UNCHECKED (match_check.py: NO MATCH, 66 words differ, ours 148 words, original 148;
 * the facing read keeps x in another float register where the original has $f1 (the pattern of
 * actor_aim_at_target), the block is filled through a0 where the original uses v0, and GCC forwards dir.x and
 * dir.z where the original reloads them; 2026-11-20: was a forced match, its two register pins and empty asm
 * dropped by the owner's rule of 2026-11-19). The forced match's notes: the dir copy is reloaded (asm +m on
 * dir.x/dir.z), a local VU0 normalize fills its block through a pointer pinned to v0, x is pinned to f1, the x
 * load sits in each arm, and fabsf is used.
 * Starts a prop turning to face a heading. The prop's heading now is atan2(x, z) of its flat forward axis in
 * degrees (0 to 360); the target is wrapped to 0..360 and the turn goes the short way round (when they are 180 or
 * more apart the current heading is shifted by 360 so the end angle is on the right side). Stores the target
 * (turn_target), the signed rate (turn_rate, the magnitude at least 1) and the angle to turn from (turn_angle),
 * and sets turning. */
#include "gameplay.h"
#include "attach.h"
#include "camera_actor.h"
#include "system.h"

/* The unit vector of *v on VU0, as camera_vu0_normalize does, but filling the 16-byte block through a pointer pinned to v0 and leaving its fourth word unwritten (as the original does). */
static __inline__ void prop_vu0_normalize(RwV3d *v)
{
    float t[4] __attribute__((aligned(16)));
    float *pa;

    pa = t;
    t[0] = v->x;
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
    v->x = t[0]; v->y = pa[1]; v->z = pa[2];
}

void prop_start_turn(Actor *actor, float target, float rate)
{
    PropData *p = (PropData *)(ACTOR_DATA(actor));
    RwV3d *f;
    RwV3d dir;
    float fx;
    float angle;

    if (actor->attach) {
        f = &path_point_position(actor->attach)->at;
        fx = f->x;
    } else {
        f = &actor->forward;
        fx = f->x;
    }
    dir.x = fx;
    dir.y = f->y;
    dir.z = f->z;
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

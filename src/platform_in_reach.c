/* platform_in_reach 0x1cd240: UNCHECKED (match_check.py: NO MATCH, 17 words differ, ours 136 words, original 136;
 * 2026-11-20: the VU0 blocks are u_long128 locals filled through a float pointer, as in npc_distance_at_least, and
 * the VU0 asm leaves $2 off its clobbers (was 113 words off)).
 * The forced match's notes: the VU0 distance copies
 * its operands into one aligned float[8] through a pinned pointer, the point and target copies are member by
 * member, and the cone branch tests 0 < reach && d <= reach in one positive condition.
 * Whether the actor is within `reach` of the point (a reach above 0); with `cone` set it must also be inside a 90
 * degree cone of the actor's facing toward the point. */
#include "platform.h"
#include "maths.h"

/* The VU0 distance as this file inlines it (as npc_distance_at_least): the two points in two 16-byte blocks,
 * u_long128 locals (maths.h) filled through a float pointer to the first, the second point at pa[4]. GCC can't
 * fold that pointer onto sp, so the stores go through it and the caller's copies are read back from their stack
 * slots, as in the original. */
static __inline__ float platform_distance(RwV3d *a, RwV3d *b)
{
    u_long128 va, vb;
    float *pa;
    float r;

    pa = (float *)&va;
    pa[0] = a->x; pa[1] = a->y; pa[2] = a->z;
    pa[4] = b->x; pa[5] = b->y; pa[6] = b->z;
    __asm__ __volatile__(
        "lqc2 $vf4, 0(%1)\n\t"
        "lqc2 $vf5, 0(%2)\n\t"
        "vsub.xyz $vf5, $vf5, $vf4\n\t"
        "vmul.xyz $vf4, $vf5, $vf5\n\t"
        "vaddy.x $vf4, $vf4, $vf4\n\t"
        "vaddz.x $vf4, $vf4, $vf4\n\t"
        "vsqrt Q, $vf4x\n\t"
        "vwaitq\n\t"
        "cfc2 $2, $vi22\n\t"
        "mtc1 $2, %0"
        : "=f"(r) : "r"(pa), "r"((float *)&vb) : "memory");
    return r;
}


int platform_in_reach(RwV3d *point, Actor *actor, int cone, float reach)
{
    RwV3d here;
    RwV3d there;
    RwV3d *p;
    float d;
    int r;

    if (!actor)
        return 0;
    if (cone) {
        here.x = point->x; here.y = point->y; here.z = point->z;
        p = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
        there.x = p->x; there.y = p->y; there.z = p->z;
        d = platform_distance(&here, &there);
        if (0.0f < reach && d <= reach)
            return actor_point_in_facing_cone(90.0f, actor, point, 0) != 0;
        return 0;
    }
    r = 0;
    if (0.0f < reach) {
        here.x = point->x; here.y = point->y; here.z = point->z;
        p = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
        there.x = p->x; there.y = p->y; there.z = p->z;
        if (platform_distance(&here, &there) <= reach)
            r = 1;
    }
    return r;
}

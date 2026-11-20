/* platform_in_reach 0x1cd240: UNCHECKED (match_check.py: NO MATCH, 113 words differ, ours 130 words, original 136;
 * the first actor's position pointer is read through other registers where the original copies it to a0 first, and
 * the floats and stack slots after it move (the pattern of npc_distance_at_least); 2026-11-20: was a forced match,
 * its register pin dropped by the owner's rule of 2026-11-19). The forced match's notes: the VU0 distance copies
 * its operands into one aligned float[8] through a pinned pointer, the point and target copies are member by
 * member, and the cone branch tests 0 < reach && d <= reach in one positive condition.
 * Whether the actor is within `reach` of the point (a reach above 0); with `cone` set it must also be inside a 90
 * degree cone of the actor's facing toward the point. */
#include "platform.h"
#include "maths.h"

/* The VU0 distance as this file inlines it: one 16-byte-aligned float[8], the operands copied into it through a
 * pinned pointer so the caller's copies are read back from their stack slots. */
static __inline__ float platform_distance(RwV3d *a, RwV3d *b)
{
    float v[8] __attribute__((aligned(16)));
    float *pa;
    float r;

    pa = v;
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
        : "=f"(r) : "r"(pa), "r"(v + 4) : "$2", "memory");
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

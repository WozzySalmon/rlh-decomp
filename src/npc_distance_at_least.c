/* npc_distance_at_least 0x135828: UNCHECKED (match_check.py: NO MATCH, 49 words differ, ours 71 words, original
 * 75; the first vector is read through a1 and v0 where the original copies it to a1 first, and the floats and the
 * stack slots after it move (4 words shorter); 2026-11-20: was a forced match, its register pin dropped by the
 * owner's rule of 2026-11-19). The forced match's notes: the VU0 distance is a file-local inline that copies both
 * points into locals and then into one aligned float[8] through a pinned pointer.
 * 1 when the distance between the two
 * actors' positions (the attachment's point when it has one) is at least
 * `distance`, measured on VU0. */
#include "npc.h"
#include "creature.h"

/* The VU0 distance as scriptent_update_common inlines it: one 16-byte-aligned float[8] filled through a pinned
 * pointer, so the caller's position copies are read back from their slots. The operands are taken by value, so
 * the points are copied once more on the way in (the original has three layers of copies). */
static __inline__ float npc_distance(RwV3d *pa0, RwV3d *pb0)
{
    RwV3d a, b;
    float v[8] __attribute__((aligned(16)));
    float *pa;
    float r;

    a.x = pa0->x; a.y = pa0->y; a.z = pa0->z;
    b.x = pb0->x; b.y = pb0->y; b.z = pb0->z;
    pa = v;
    pa[0] = a.x; pa[1] = a.y; pa[2] = a.z;
    pa[4] = b.x; pa[5] = b.y; pa[6] = b.z;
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

int npc_distance_at_least(Actor *actor, Actor *other, float distance)
{
    RwV3d a, b;
    RwV3d *pa = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
    RwV3d *pb;

    a.x = pa->x; a.y = pa->y; a.z = pa->z;
    pb = other->attach ? actor_target_position(other->attach) : &other->pos;
    b.x = pb->x; b.y = pb->y; b.z = pb->z;
    return distance <= npc_distance(&a, &b);
}

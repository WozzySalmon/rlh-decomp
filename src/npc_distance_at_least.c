/* npc_distance_at_least 0x135828: byte for byte the original's (match_check.py: MATCH, 2026-11-20, in plain C: the
 * VU0 blocks are two u_long128 locals filled through a float pointer, and the VU0 asm leaves $2 off its clobbers).
 * 1 when the distance between the two
 * actors' positions (the attachment's point when it has one) is at least
 * `distance`, measured on VU0. */
#include "npc.h"
#include "creature.h"

/* The VU0 distance as scriptent_update_common inlines it (inferred): both points copied into locals, then into
 * two 16-byte blocks (u_long128, maths.h) through one float pointer to the first, the second point at p[4], which
 * is the next block on the stack (vb is declared first, so it sits above va). The asm writes $2 (cfc2) without
 * naming it as clobbered, as the original's evidently did: the compiler gives the first block's pointer v0. */
static __inline__ float npc_distance(RwV3d *pa0, RwV3d *pb0)
{
    RwV3d a, b;
    u_long128 vb, va;
    float *p, *q;
    float r;

    a.x = pa0->x; a.y = pa0->y; a.z = pa0->z;
    b.x = pb0->x; b.y = pb0->y; b.z = pb0->z;
    p = (float *)&va;
    q = (float *)&vb;
    p[0] = a.x; p[1] = a.y; p[2] = a.z;
    p[4] = b.x; p[5] = b.y; p[6] = b.z;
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
        : "=f"(r) : "r"(p), "r"(q) : "memory");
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

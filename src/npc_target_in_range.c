/* npc_target_in_range 0x134970: byte for byte the original's (match_check.py: MATCH, 2026-11-14, since the flags
 * and flags2 test is one 64-bit mask, the height test is a software double, the VU0 distance copies two aligned
 * float[4] slots into one float[8] through a pinned pointer, the exits share one return-0 and one return-1 label
 * (yes before none), and two empty memory barriers keep the stats pointer in v0).
 * 1 when the character's target is alive
 * (not flagged 0xc / flags2 bit 0, tested as one 64-bit mask over flags and flags2, health above 0) and within reach: the
 * 3D distance (on VU0) is at most the near range, or at most the far range
 * scaled by the target's answer to message 0x39. The height test the
 * original makes compares the actor's own height with itself (always 0), so
 * it never rejects (verified from the disassembly). */
#include "npc.h"
#include "creature.h"
#include "system.h"

/* The VU0 distance as this file inlines it: the caller copies the two points into aligned float[4] slots, and
 * this one copies those again into one aligned float[8] through a pinned pointer. */
static __inline__ float npc_distance(float *a, float *b)
{
    float v[8] __attribute__((aligned(16)));
    register float *pa asm("$3");   /* nudge: the original reaches the first vector through v1 */
    float r;

    pa = v;
    pa[0] = a[0]; pa[1] = a[1]; pa[2] = a[2];
    pa[4] = b[0]; pa[5] = b[1]; pa[6] = b[2];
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

int npc_target_in_range(Actor *actor, Actor *target)
{
    Npc *npc = (Npc *)actor;
    RwV3d a, b;
    RwV3d *pa, *pb;
    float va[4] __attribute__((aligned(16)));
    float vb[4] __attribute__((aligned(16)));
    double dy;
    float distance, far_reach, near_reach;
    float reply;

    if (target == 0)
        goto none;
    if (*(unsigned long long *)&target->flags & 0x10000000cULL)
        goto none;
    if (((Npc *)target)->health <= 0)
        goto none;
    pa = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
    a.x = pa->x; a.y = pa->y; a.z = pa->z;
    pb = target->attach ? actor_target_position(target->attach) : &target->pos;
    b.x = pb->x; b.y = pb->y; b.z = pb->z;
    dy = a.y - a.y;
    if (dy < 0.0)
        dy = 0.0 - dy;
    if (dy >= 1.0)
        goto none;
    va[0] = a.x; va[1] = a.y; va[2] = a.z;
    vb[0] = b.x; vb[1] = b.y; vb[2] = b.z;
    distance = npc_distance(va, vb);
    asm volatile("" ::: "memory");   /* nudge: with the one after the call, keeps the stats pointer loads in v0 as the original has them */
    reply = 0.0f;
    far_reach = (float)npc->stats->far_range;
    actor_send_message(target, actor, 0x39, (int)&reply, 0);
    asm volatile("" ::: "memory");   /* nudge: see the one above */
    far_reach = far_reach * reply;
    near_reach = (float)npc->stats->near_range;
    if (distance <= near_reach)
        goto yes;
    if (!(distance <= far_reach))
        goto none;
yes:
    return 1;
none:
    return 0;
}

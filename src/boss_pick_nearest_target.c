/* boss_pick_nearest_target 0x1075a0: UNCHECKED (match_check.py: NO MATCH, 62 words differ, ours 88 words, original 90; the loop over the kind 0x4b actors, the VU0 distance and the selection match in shape, and the candidate's first position word is now copied in each arm of the attach test as the original's is; the original copies each position through three stack structures (its inline distance function's by-value arguments) and reloads them when it copies them into the two VU0 operands, where ours forwards the registers, and its registers differ (the loop cursor in s1 against our s0, the aligned operand at s0 against our s2)).
 * Picks the actor of kind 0x4b closest to this boss (the distance taken on VU0 between the boss's position, the attach
 * point's when attached, and the candidate's) and stores it in boss_nearest_target (0 when there is none). Despite
 * the port's old name it does not turn the boss (verified: disassembly; roles inferred). */
#include "creature_update.h"
#include "boss.h"
#include "maths.h"
#include "path.h"

OWN(0x40f56c, Actor *boss_nearest_target);   /* boss.h names it */

/* The distance from a to b on VU0 (vsub, vmul, vaddy / vaddz, vsqrt) with the root left in v0 ($2), the arguments
 * passed by value as the original's inline does (verified: disassembly). */
static __inline__ float vu0_distance_v0(RwV3d *a, RwV3d *b)
{
    RwV3d va __attribute__((aligned(16)));
    RwV3d vb __attribute__((aligned(16)));
    float r;

    va.x = a->x; va.y = a->y; va.z = a->z;
    vb.x = b->x; vb.y = b->y; vb.z = b->z;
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
        : "=f"(r) : "r"(&va), "r"(&vb) : "$2", "memory");
    return r;
}

void boss_pick_nearest_target(Creature *creature)
{
    RwV3d mine;
    RwV3d theirs;
    RwV3d arg_a;
    RwV3d arg_b;
    RwV3d *p;
    Actor *candidate;
    Actor *best;
    float best_distance;
    float distance;

    p = creature->attach ? actor_target_position(creature->attach) : &creature->pos;
    mine.x = p->x;
    mine.y = p->y;
    mine.z = p->z;
    best = 0;
    best_distance = 1.0e37f;
    for (candidate = kind_lists[0x4b].first; candidate; candidate = candidate->next_of_kind) {
        if (candidate->attach) {
            p = actor_target_position(candidate->attach);
            theirs.x = p->x;
        } else {
            p = &candidate->pos;
            theirs.x = p->x;
        }
        theirs.y = p->y;
        theirs.z = p->z;
        arg_a.x = mine.x; arg_a.y = mine.y; arg_a.z = mine.z;
        arg_b.x = theirs.x; arg_b.y = theirs.y; arg_b.z = theirs.z;
        distance = vu0_distance_v0(&arg_a, &arg_b);
        if (distance < best_distance) {
            best_distance = distance;
            best = candidate;
        }
    }
    boss_nearest_target = best;
}

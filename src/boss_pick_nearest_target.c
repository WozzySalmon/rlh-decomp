/* boss_pick_nearest_target 0x1075a0: UNCHECKED (match_check.py: NO MATCH, 5 words differ, ours 90 words, original
 * 90; the second VU0 operand's address and the best candidate swap saved registers (s3 / s2 where the original has
 * s2 / s3), as in weapon_nearest_target; 2026-11-20: was a forced match, its register pin dropped by the owner's
 * rule of 2026-11-19). The candidate's x is read after the attach if/else, and the two VU0 operands go into one
 * aligned float[8] (v[0] frame-relative, the rest through pa and pb) from the by-value copies.
 * Picks the actor of kind 0x4b closest to this boss (the distance taken on VU0 between the boss's position, the attach
 * point's when attached, and the candidate's) and stores it in boss_nearest_target (0 when there is none). Despite
 * the port's old name it does not turn the boss (verified: disassembly; roles inferred). */
#include "creature_update.h"
#include "actor_kind.h"
#include "boss.h"
#include "maths.h"
#include "path.h"

OWN(0x40f56c, Actor *boss_nearest_target);   /* boss.h names it */

/* The distance's operand block, as the original's inline distance function (its two points passed by value) leaves it:
 * the by-value copies arg_a and arg_b sit in frame slots, and both operands go into one 16-byte-aligned float[8] (the
 * second at v[4..6]), filled through pointers GCC cannot see through, so the six words are read back from the copies
 * (verified: disassembly; the scheme is vu0a's, research/replay-match/results/vu0a.md). */
void boss_pick_nearest_target(Creature *creature)
{
    RwV3d mine;
    RwV3d theirs;
    RwV3d arg_a;
    RwV3d arg_b;
    float v[8] __attribute__((aligned(16)));
    float *pa;   /* the operand block's two bases */
    float *pb;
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
    candidate = kind_lists[KIND_BOGUSACTOR_4B].first;
    if (candidate) {
        pa = v;
        pb = pa + 4;
        do {
            RwV3d *q;

            if (candidate->attach)
                q = actor_target_position(candidate->attach);
            else
                q = &candidate->pos;
            theirs.x = q->x;
            theirs.y = q->y;
            theirs.z = q->z;
            arg_a.x = mine.x; arg_a.y = mine.y; arg_a.z = mine.z;
            arg_b.x = theirs.x; arg_b.y = theirs.y; arg_b.z = theirs.z;
            v[0] = arg_a.x;          /* the first store stays frame-relative, the rest go through pa (as the original's) */
            pa[1] = arg_a.y; pa[2] = arg_a.z;
            pa[4] = arg_b.x; pa[5] = arg_b.y; pa[6] = arg_b.z;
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
                : "=f"(distance) : "r"(pa), "r"(pb) : "$2", "memory");
            if (distance < best_distance) {
                best_distance = distance;
                best = candidate;
            }
            candidate = candidate->next_of_kind;
        } while (candidate);
    }
    boss_nearest_target = best;
}

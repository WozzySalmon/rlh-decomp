/* boss_bfg_phase1_attack 0x10c7c0: UNCHECKED (match_check.py: NO MATCH, 55 words differ, ours 97 words, original 101; the loop, message 114, both attach-point tests and the selection match; what still differs is how the two points fill the VU0 operands: the original writes them through the two stack records and reloads some of them off the records (its second operand's stores go through the first's base register), ours keeps them in float registers and is 4 words short).
 * Picks, among the actors of kind 0x3a (kind_lists[0x3a]), the one closest to this boss (the VU0 distance between the
 * position the boss has, or its attach point's, and the candidate's) that answers message 114 with 0; returns it, or 0
 * (verified: disassembly; the role is inferred from the port's note). */
#include "creature_update.h"
#include "maths.h"

/* The VU0 distance of maths.h's vu0_distance, but with the two operands' addresses in registers and the root's bits
 * read into v0 ($2), as the original does (verified: disassembly; the shared inline reads them into $8). */
static __inline__ float vu0_distance_v0(RwV3d *a, RwV3d *b)
{
    float va[8] __attribute__((aligned(16)));
    float r;

    va[0] = a->x; va[1] = a->y; va[2] = a->z;
    va[4] = b->x; va[5] = b->y; va[6] = b->z;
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
        : "=f"(r) : "r"(&va[0]), "r"(&va[4]) : "$2", "memory");
    return r;
}

Actor *boss_bfg_phase1_attack(Creature *creature)
{
    RwV3d mine;
    RwV3d theirs;
    RwV3d arg_a;
    RwV3d arg_b;
    RwV3d *p;
    /* Pinned to a0: the original keeps the candidate's position pointer in a0 across both arms of the test (the
     * address in the branch-likely's delay slot, the call's result copied into it after), and no source form I
     * tried put it there (verified: disassembly; the pin writes no instruction). */
    register RwV3d *q asm("$4");
    Actor *candidate;
    Actor *best;
    float best_distance;
    float distance;
    int reply;

    p = creature->attach ? actor_target_position(creature->attach) : &creature->pos;
    mine.x = p->x;
    mine.y = p->y;
    mine.z = p->z;
    best = 0;
    best_distance = 1.0e37f;
    for (candidate = kind_lists[0x3a].first; candidate; candidate = candidate->next_of_kind) {
        reply = 0;
        actor_send_message(candidate, (Actor *)creature, 114, (int)&reply, 0);
        if (reply)
            continue;
        if (candidate->attach)
            q = actor_target_position(candidate->attach);
        else
            q = &candidate->pos;
        theirs.x = q->x;
        theirs.y = q->y;
        theirs.z = q->z;
        arg_a.x = mine.x; arg_a.y = mine.y; arg_a.z = mine.z;
        arg_b.x = theirs.x; arg_b.y = theirs.y; arg_b.z = theirs.z;
        distance = vu0_distance_v0(&arg_a, &arg_b);
        if (distance < best_distance) {
            best_distance = distance;
            best = candidate;
        }
    }
    return best;
}

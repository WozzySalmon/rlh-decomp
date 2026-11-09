/* boss_bfg_phase1_attack 0x10c7c0: UNCHECKED (match_check.py: NO MATCH, 64 words differ, ours 97 words, original 101; the loop, message and selection match; the original copies the two points through two stack records and reloads some of them when it fills the VU0 operands (the second operand's stores go through the first's base register), ours forwards them all).
 * Picks, among the actors of kind 0x3a (kind_lists[0x3a]), the one closest to this boss (the VU0 distance between the
 * position the boss has, or its attach point's, and the candidate's) that answers message 114 with 0; returns it, or 0
 * (verified: disassembly; the role is inferred from the port's note). */
#include "creature_update.h"
#include "maths.h"

static __inline__ float vu0_distance_v0(RwV3d *a, RwV3d *b)
{
    float v[8] __attribute__((aligned(16)));
    float r;

    v[0] = a->x; v[1] = a->y; v[2] = a->z;
    v[4] = b->x; v[5] = b->y; v[6] = b->z;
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
        : "=f"(r) : "r"(&v[0]), "r"(&v[4]) : "$2", "memory");
    return r;
}

Actor *boss_bfg_phase1_attack(Creature *creature)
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
        p = candidate->attach ? actor_target_position(candidate->attach) : &candidate->pos;
        theirs.x = p->x;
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
    return best;
}

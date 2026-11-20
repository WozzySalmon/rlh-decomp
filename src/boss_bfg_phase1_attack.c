/* boss_bfg_phase1_attack 0x10c7c0: UNCHECKED (match_check.py: NO MATCH, 60 words differ, ours 98 words, original
 * 101; the first vector is reached through a0 where the original has v0 (the pattern of npc_distance_at_least),
 * which turns a beql into beq and adds a jump; the reply test's registers follow; 2026-11-20: was a forced match,
 * its two register pins dropped by the owner's rule of 2026-11-19). The forced match's notes: the VU0 distance
 * copies its operands into one aligned float[8] through a pinned pointer (as scriptent_update_common) and the
 * reply is tested through a v0 pin.
 * Picks, among the actors of kind 0x3a (kind_lists[0x3a]), the one closest to this boss (the VU0 distance between the
 * position the boss has, or its attach point's, and the candidate's) that answers message 114 with 0; returns it, or 0
 * (verified: disassembly; the role is inferred from the port's note). */
#include "creature_update.h"
#include "actor_kind.h"
#include "maths.h"

/* The VU0 distance of maths.h's vu0_distance, but with the two operands' addresses in registers and the root's bits
 * read into v0 ($2), as the original does (verified: disassembly; the shared inline reads them into $8). */
static __inline__ float vu0_distance_v0(RwV3d *a, RwV3d *b)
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

Actor *boss_bfg_phase1_attack(Creature *creature)
{
    RwV3d mine;
    RwV3d theirs;
    RwV3d arg_a;
    RwV3d arg_b;
    RwV3d *p;
    RwV3d *q;
    Actor *candidate;
    Actor *best;
    float best_distance;
    float distance;
    int reply;
    int r;

    p = creature->attach ? actor_target_position(creature->attach) : &creature->pos;
    mine.x = p->x;
    mine.y = p->y;
    mine.z = p->z;
    best = 0;
    best_distance = 1.0e37f;
    for (candidate = kind_lists[KIND_SHIELD_RECHARGE_POINT].first; candidate; candidate = candidate->next_of_kind) {
        reply = 0;
        actor_send_message(candidate, (Actor *)creature, MSG_QUERY_STATE, (int)&reply, 0);
        r = reply;
        if (r)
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

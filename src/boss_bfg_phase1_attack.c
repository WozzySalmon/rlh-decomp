/* boss_bfg_phase1_attack 0x10c7c0: byte for byte the original's (match_check.py: MATCH, 2026-11-21, since the VU0
 * distance is written out in the loop with maths.h's VU0_DISTANCE_T8 on an aligned float[8] among the locals).
 * Picks, among the actors of kind 0x3a (kind_lists[0x3a]), the one closest to this boss (the VU0 distance between the
 * position the boss has, or its attach point's, and the candidate's) that answers message 114 with 0; returns it, or 0
 * (verified: disassembly; the role is inferred from the port's note). */
#include "creature_update.h"
#include "actor_kind.h"
#include "maths.h"

Actor *boss_bfg_phase1_attack(Creature *creature)
{
    RwV3d mine;
    RwV3d theirs;
    RwV3d arg_a;
    RwV3d arg_b;
    float t[8] __attribute__((aligned(16)));   /* the VU0 distance's two points */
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
        VU0_DISTANCE_T8(distance, t, arg_a, arg_b);
        if (distance < best_distance) {
            best_distance = distance;
            best = candidate;
        }
    }
    return best;
}

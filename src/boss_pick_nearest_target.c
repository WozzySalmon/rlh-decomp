/* boss_pick_nearest_target 0x1075a0: byte for byte the original's (match_check.py: MATCH, 2026-11-21, since the
 * VU0 distance is maths.h's VU0_DISTANCE_T8_V0 on the function's aligned float[8], written out in the loop, as in
 * weapon_nearest_target; 5 words differed before). 2026-11-20: was a forced match, its register pin dropped by the
 * owner's rule of 2026-11-19. The candidate's x is read after the attach if/else.
 * Picks the actor of kind 0x4b closest to this boss (the distance taken on VU0 between the boss's position, the attach
 * point's when attached, and the candidate's) and stores it in boss_nearest_target (0 when there is none). Despite
 * the port's old name it does not turn the boss (verified: disassembly; roles inferred). */
#include "creature_update.h"
#include "actor_kind.h"
#include "boss.h"
#include "maths.h"
#include "path.h"

OWN(0x40f56c, Actor *boss_nearest_target);   /* boss.h names it */

/* The distance's operands, as the original leaves them: the copies arg_a and arg_b sit in frame slots, and both
 * operands go into one 16-byte-aligned float[8] (the second at v[4..6]), so the six words are read back from the
 * copies (verified: disassembly). */
void boss_pick_nearest_target(Creature *creature)
{
    RwV3d mine;
    RwV3d theirs;
    RwV3d arg_a;
    RwV3d arg_b;
    float v[8] __attribute__((aligned(16)));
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
            VU0_DISTANCE_T8_V0(distance, v, arg_a, arg_b);
            if (distance < best_distance) {
                best_distance = distance;
                best = candidate;
            }
            candidate = candidate->next_of_kind;
        } while (candidate);
    }
    boss_nearest_target = best;
}

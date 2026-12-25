/* creature_search 0x11c768: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * update of a searching creature. If it finds an attack target it drops its route node and stops; otherwise it
 * follows its path and, at the end of the route (route flag 0x40000000 clear), runs to its move target at the
 * armour record's +0x14 radius, and goes to CREATURE_STATE_IDLE on arrival. (inferred: roles; verified: the branches) */
#include "creature_update.h"
#include "path.h"

void creature_search(Creature *creature)
{
    Actor *self = (Actor *)creature;

    if (creature_find_attack_target(creature)) {
        creature->route_node = 0;
        return;
    }
    if (!path_follow_step(self, 0))
        return;
    creature->route_flags &= ~0x20000000u;
    creature->route_node = 0;
    if ((creature->route_flags & 0x40000000) == 0) {
        if (!path_step_run(self, (PathNode *)&creature->move_target, (float)creature->armor->near_range))
            return;
    }
    creature->state = CREATURE_STATE_IDLE;
}

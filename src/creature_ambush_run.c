/* creature_ambush_run 0x11a798: a creature running to its ambush spot:
 * with no target it goes to CREATURE_STATE_IDLE; otherwise it follows its
 * route, drops route flag 0x20000000 and the route node, and on reaching the
 * end of the route runs to its move target, then idles and poses
 * (creature_ambush_pose). Route flag 0x40000000 sends it to
 * CREATURE_STATE_IDLE instead. */
#include "creature_update.h"
#include "path.h"

void creature_ambush_run(Creature *creature)
{
    Actor *self = (Actor *)creature;
    Actor *target = creature->target;

    if (target) {
        creature->ambush_target = target;
        if (!path_follow_step(self, 0))
            return;
        creature->route_flags &= ~0x20000000u;
        creature->route_node = 0;
        if ((creature->route_flags & 0x40000000) == 0) {
            if (!path_step_run(self, (PathNode *)&creature->move_target, ACTOR_FIELD(creature, float, 0x1d0)))
                return;
            actor_start_idle(self);
            creature_ambush_pose(creature, target);
            return;
        }
    }
    creature->state = CREATURE_STATE_IDLE;
}

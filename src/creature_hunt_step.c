/* creature_hunt_step 0x119528: one step of a hunting creature: the chase check, then (still chasing) clear the route node, set AI flag 1, scale the clip rate by the formation speed (max 1.0) when in a formation, and close in on the target at 1.5. */
#include "creature.h"
#include "creature_update.h"

int creature_hunt_step(Creature *creature)
{
    Actor *target = creature->target;

    if (!creature_chase_check(creature))
        return 0;
    creature->route_node = 0;
    creature->ai_flags |= 1;
    if (creature->formation_index >= 0) {
        if (formation_speed(creature) <= 1.0f)
            creature->anim->rate = formation_speed(creature);
        else
            creature->anim->rate = 1.0f;
    }
    return actor_close_in_on_target((Actor *)creature, target, 1.5f, 0.0f, 2);
}

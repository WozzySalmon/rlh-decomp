/* actor_set_controlled 0x192390: Stores the actor the player controls. */
#include "gameplay.h"

void actor_set_controlled(Actor *actor)
{
    controlled_actor = actor;
}

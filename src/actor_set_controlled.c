/* actor_set_controlled 0x192390: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Stores the actor the player controls. */
#include "gameplay.h"

void actor_set_controlled(Actor *actor)
{
    controlled_actor = actor;
}

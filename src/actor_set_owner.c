/* actor_set_owner 0x192cb8: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Stores the actor's owner. */
#include "actor.h"

void actor_set_owner(Actor *actor, Actor *owner)
{
    actor->owner = owner;
}

/* actor_set_owner 0x192cb8: stores the actor's owner. */
#include "actor.h"

void actor_set_owner(Actor *actor, Actor *owner)
{
    actor->owner = owner;
}

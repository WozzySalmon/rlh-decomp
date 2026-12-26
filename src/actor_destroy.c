/* actor_destroy 0x18b130: Frees an actor's model, body and armour and, when bit 0 of flags is set, returns its slot to
 * the actor pool. */
#include "actor_create.h"

void actor_destroy(Actor *actor, int flags)
{
    actor_free_model(actor);
    if (flags & 1)
        actor_pool_release(actor);
}

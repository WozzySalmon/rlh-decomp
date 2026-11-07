/* actor_pool_release 0x195518: returns an actor to the actor pool. */
#include "pool.h"

void actor_pool_release(void *actor)
{
    pool_release(&actor_pool, actor);
}

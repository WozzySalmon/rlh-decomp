/* actor_pool_take 0x195678: Takes a free actor slot from the actor pool. */
#include "pool.h"

void *actor_pool_take(void)
{
    return pool_take(&actor_pool);
}

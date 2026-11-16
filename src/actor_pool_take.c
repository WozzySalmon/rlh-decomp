/* actor_pool_take 0x195678: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Takes a free actor slot from the actor pool. */
#include "pool.h"

void *actor_pool_take(void)
{
    return pool_take(&actor_pool);
}

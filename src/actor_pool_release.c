/* actor_pool_release 0x195518: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Returns an actor to the actor pool. */
#include "pool.h"

void actor_pool_release(void *actor)
{
    pool_release(&actor_pool, actor);
}

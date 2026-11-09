/* actor_list 0x1956b8: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Returns 0x523638, the actor pool's cursor word &actor_pool.next (verified; same value
 * actor_pools_init stores at 0x410148). The address is built in two steps (pool base,
 * then +0x20 in the delay slot): written through a Pool pointer. */
#include "pool.h"

int *actor_list(void)
{
    Pool *p = &actor_pool;
    return &(p + 0)->next;
}

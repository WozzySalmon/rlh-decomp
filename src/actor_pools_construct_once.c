/* actor_pools_construct_once 0x1bae00: byte for byte the original's (match_check.py: MATCH, 2026-11-09).
 * Constructs the actor pool on its first reference and then the body pool on its first (the last call is a tail call), counting references in the two gp-relative words 0x411464 and 0x411460 (verified). */
#include "pool.h"

OWN(0x411460, int body_pool_refs);    /* pool.h names them */
OWN(0x411464, int actor_pool_refs);

void actor_pools_construct_once(void)
{
    if (++actor_pool_refs == 1)
        pool_construct(&actor_pool);
    if (++body_pool_refs == 1)
        pool_construct(&body_pool);
}

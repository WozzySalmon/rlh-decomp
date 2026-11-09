/* actor_pool_set_name 0x1bad90: byte for byte the original's (match_check.py: MATCH, 2026-11-09).
 * Names the actor pool (verified). The export's range runs 23 words further: from +0x10 a second routine (inferred: the reference-counted destroy of both pools, the opposite of actor_pools_construct_once: body_pool_refs--, pool_destroy(&body_pool, 2) at zero, then the same for the actor pool); it has no name or file of its own here and is not compared. */
#include "pool.h"

void actor_pool_set_name(const char *name)
{
    pool_set_name(&actor_pool, name);
}

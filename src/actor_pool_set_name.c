/* actor_pool_set_name 0x1bad90: byte for byte the original's (match_check.py: MATCH, 2026-11-09).
 * Names the actor pool (verified). The export's range also holds actor_pools_unref (0x1bada0), written below. */
#include "pool.h"

OWN(0x411460, int body_pool_refs);    /* pool.h names them */
OWN(0x411464, int actor_pool_refs);

void actor_pool_set_name(const char *name)
{
    pool_set_name(&actor_pool, name);
}

/* actor_pools_unref 0x1bada0 (no export entry: the export folds it into actor_pool_set_name's range, so it is
 * written here, right after it, and compared as part of it). This file's copy of body_pool_unref, the
 * opposite of actor_pools_construct_once: drops the body pool's and then the actor pool's reference count and
 * destroys each pool (flags 2) when its count reaches zero (verified from the words). Nothing calls it directly
 * (inferred: a static destructor, reached through the destructor list). */
void actor_pools_unref(void)
{
    if (--body_pool_refs == 0)
        pool_destroy(&body_pool, 2);
    if (--actor_pool_refs == 0)
        pool_destroy(&actor_pool, 2);
}

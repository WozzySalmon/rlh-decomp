/* pool_construct 0x1ba8a0: byte for byte the original's (match_check.py: MATCH, 2026-11-09).
 * Builds a pool object: no storage, no refill routine, empty name, and adds it to pool_list (count at the gp-relative word 0x4104b8, this file's and pool_destroy's own) (verified). The original returns the pool pointer (verified). */
#include "pool.h"

OWN(0x4104b8, int pool_count);

Pool *pool_construct(Pool *pool)
{
    pool->records = 0;
    pool->items = 0;
    pool_set_refill_callback(pool, 0);
    pool_free_storage(pool);
    pool_set_name(pool, "");
    pool_list[pool_count++] = pool;
    return pool;
}

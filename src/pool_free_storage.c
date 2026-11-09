/* pool_free_storage 0x1bab80: byte for byte the original's (match_check.py: MATCH, 2026-11-09).
 * Frees a pool's backing memory if it has any and zeroes every field of the storage; always returns 1 (verified: the words set v0 = 1 on every path). The stores are in the order the scheduler needs: the last store in source is the first emitted after the branch. */
#include "pool.h"
#include "save.h"

int pool_free_storage(Pool *pool)
{
    if (pool->records) {
        mem_free_tracked((void *)pool->records);
        pool->records = 0;
        pool->items = 0;
    }
    pool->align = 0;
    pool->element_size = 0;
    pool->header_size = 0;
    pool->count = 0;
    pool->stride = 0;
    pool->next = 0;
    return 1;
}

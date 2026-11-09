/* pool_build_free_list 0x1bab28: byte for byte the original's (match_check.py: MATCH, 2026-11-09).
 * Numbers every record of a pool (the index is the record's first word) and fills the items array with each record's element address; every element is free (next = 0) (verified; the trial candidate research/matching-trial/pool_build_free_list.c, converted to pool.h's Pool). */
#include "pool.h"

void pool_build_free_list(Pool *pool)
{
    int i;

    pool->next = 0;
    for (i = 0; i < pool->count; i++) {
        char *slot = (char *)pool->records + pool->stride * i;
        *(int *)slot = i;
        pool->items[i] = slot + pool->header_size;
    }
}

/* pool_destroy 0x1ba918: byte for byte the original's (match_check.py: MATCH, 2026-12-24, since it is two plain
 * loops over the list).
 * Frees the pool's storage, finds it in pool_list, shifts the later entries down by one (the copy runs one past the
 * last entry, reading pool_list[n]), lowers the count and, when bit 0 of flags is set, frees the pool object itself
 * with a tail call to mem_free_any (verified from the words and the matching instructions). */
#include "pool.h"
#include "mem.h"

OWN(0x4104b8, int pool_count);

void pool_destroy(Pool *pool, int flags)
{
    int i;

    pool_free_storage(pool);
    for (i = 0; i < pool_count; i++)
        if (pool_list[i] == pool)
            break;
    for (; i < pool_count; i++)
        pool_list[i] = pool_list[i + 1];
    pool_count--;
    if (flags & 1)
        mem_free_any(pool);
}

/* pool_destroy 0x1ba918: UNCHECKED (match_check.py: NO MATCH, 47 words differ, ours 57 words, original 56; the loop structure: the original tests the count once (`blez`), peels the first compare of the search loop and keeps the count in two registers; for/while/do-while variants (8 tried) all give another shape).
 * Frees the pool's storage, finds it in pool_list, shifts the later entries down by one (the copy runs one past the last entry, reading pool_list[n]), lowers the count and, when bit 0 of flags is set, frees the pool object itself with a tail call to mem_free_any (verified from the words; the loop shape is not). */
#include "pool.h"
#include "mem.h"

OWN(0x4104b8, int pool_count);

void pool_destroy(Pool *pool, int flags)
{
    int n;
    int i;

    pool_free_storage(pool);
    n = pool_count;
    for (i = 0; i < n; i++) {
        if (pool_list[i] == pool)
            break;
    }
    for (; i < n; i++)
        pool_list[i] = pool_list[i + 1];
    pool_count = n - 1;
    if (flags & 1)
        mem_free_any(pool);
}

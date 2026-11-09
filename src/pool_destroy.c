/* pool_destroy 0x1ba918: UNCHECKED (match_check.py: NO MATCH, 38 words differ, ours 56 words, original 56; the
 * original peels the search loop's first iteration (its first test is `blez n`, then pool_list[0] is compared, then
 * `i = 1` and a `while (i < n)` loop whose exit is threaded past the shift loop's test); this compiler keeps a top
 * test in one block for every shape tried. Written here as the guarded do-while that comes closest).
 * Frees the pool's storage, finds it in pool_list, shifts the later entries down by one (the copy runs one past the
 * last entry, reading pool_list[n]), lowers the count and, when bit 0 of flags is set, frees the pool object itself
 * with a tail call to mem_free_any (verified from the words; the loop shape is not). */
#include "pool.h"
#include "mem.h"

OWN(0x4104b8, int pool_count);

void pool_destroy(Pool *pool, int flags)
{
    int n;
    int i;

    pool_free_storage(pool);
    n = pool_count;
    i = 0;
    if (n > 0) {
        do {
            if (pool_list[i] == pool)
                break;
            i++;
        } while (i < n);
    }
    for (; i < n; i++)
        pool_list[i] = pool_list[i + 1];
    pool_count = n - 1;
    if (flags & 1)
        mem_free_any(pool);
}

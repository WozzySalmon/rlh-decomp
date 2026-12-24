/* pool_destroy 0x1ba918: UNCHECKED (match_check.py: NO MATCH, 9 words differ, ours 56 words, original 56; the
 * element count stays in v0 and a3 where the original keeps it in a3 and t1; 2026-11-20: was a forced match, its
 * register pin and empty asm dropped by the owner's rule of 2026-11-19). The forced match's notes: the search and
 * shift guards read pool_count directly, the count is copied through a temporary into a pinned local, and an empty
 * dollar-8 barrier in the guard places the bound copy in the branch's delay slot.
 * Frees the pool's storage, finds it in pool_list, shifts the later entries down by one (the copy runs one past the
 * last entry, reading pool_list[n]), lowers the count and, when bit 0 of flags is set, frees the pool object itself
 * with a tail call to mem_free_any (verified from the words and the matching instructions). */
#include "pool.h"
#include "mem.h"

OWN(0x4104b8, int pool_count);

void pool_destroy(Pool *pool, int flags)
{
    int n;
    int i, t;

    pool_free_storage(pool);
    t = pool_count;
    DEBUG_STUB();
    n = t;
    i = 0;
    if (n > 0) {
        while (i < pool_count && pool_list[i] != pool)
            i++;
        if (i < pool_count) {
            do {
                pool_list[i] = pool_list[i + 1];
                i++;
            } while (i < n);
        }
    }
    pool_count = pool_count - 1;
    if (flags & 1)
        mem_free_any(pool);
}

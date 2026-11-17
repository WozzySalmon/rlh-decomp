/* pool_destroy 0x1ba918: byte for byte the original's (match_check.py: MATCH, 2026-11-17, since the search and shift guards read pool_count directly, the count is copied through a temporary into a pinned local, and two empty dollar-8 barriers place the bound copy in the guard delay slot and the list base in t0).
 * Frees the pool's storage, finds it in pool_list, shifts the later entries down by one (the copy runs one past the
 * last entry, reading pool_list[n]), lowers the count and, when bit 0 of flags is set, frees the pool object itself
 * with a tail call to mem_free_any (verified from the words and the matching instructions). */
#include "pool.h"
#include "mem.h"

OWN(0x4104b8, int pool_count);

void pool_destroy(Pool *pool, int flags)
{
    register int n asm("$7");
    int i, t;

    pool_free_storage(pool);
    /* nudge: keeping $8 out of the early pseudos puts the loop bound in t1 and the list base in t0. */
    asm volatile("" ::: "$8");
    t = pool_count;
    n = t;
    i = 0;
    if (n > 0) {
        /* nudge: the same $8 barrier inside the guard keeps the bound copy in the branch's delay slot. */
        asm volatile("" ::: "$8");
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

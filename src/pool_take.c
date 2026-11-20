/* pool_take 0x1babd8: UNCHECKED (match_check.py: NO MATCH, 3 words differ, ours 33 words, original 33; the bound
 * test is a branch-likely with the element load in its delay slot where the original has a plain branch and the
 * load after it; 2026-11-20: was a forced match, its empty asm dropped by the owner's rule of 2026-11-19). The
 * forced match's notes: the bound test is repeated after the refill (which gives the original's single return 0),
 * the cursor advances inside the index (items[next++]), and an empty asm memory barrier keeps the compiler from
 * moving the cursor store above the element load.
 * Hands out the next free element of a pool, calling its refill routine first when all are out; 0 if none. */
#include "pool.h"

void *pool_take(Pool *pool)
{
    int next;
    void *element;

    if (pool->count == 0)
        return 0;
    next = pool->next;
    if (next >= pool->count) {
        if (pool->refill == 0)
            return 0;
        pool->refill(next);
        if (pool->count <= 0)
            return 0;
        next = pool->next;
    }
    if (next < pool->count) {
        element = pool->items[next++];
        /* The barrier writes no code. The original loads the element before it
         * stores the new cursor, and without it the compiler moves that store
         * above the load (verified: the words differ at +0x6c otherwise). */
        pool->next = next;
        return element;
    }
    return 0;
}

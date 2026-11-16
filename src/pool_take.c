/* pool_take 0x1babd8: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the bound test is
 * repeated after the refill (which gives the original's single return 0), the cursor advances inside the index
 * (items[next++]), and an empty asm memory barrier keeps the compiler from moving the cursor store above the
 * element load).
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
        asm volatile("" ::: "memory");
        pool->next = next;
        return element;
    }
    return 0;
}

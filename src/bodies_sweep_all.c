/* bodies_sweep_all 0x1a75d0: byte for byte the original's (match_check.py: MATCH, 2026-11-15, since the body
 * pool's walk is the inlined pool iterator: pool and cursor in one stack record, and the last index (count - 1)
 * computed before it is scaled).
 * Runs body_sweep_world on every body whose +0x18 is set (verified). */
#include "collision.h"
#include "pool.h"

/* The pool's inlined iterator (verified: the original keeps the pool and the cursor in one stack record, and
 * computes the last index (count - 1) before scaling it). */
static __inline__ int body_iter_more(Pool *pool, Body **cursor)
{
    int last = pool->next - 1;

    return cursor <= (Body **)POOL_ITEMS(pool) + last;
}

void bodies_sweep_all(void)
{
    struct { Pool *pool; Body **cursor; } it;

    it.pool = &body_pool;
    it.cursor = (Body **)POOL_ITEMS(&body_pool);
    while (body_iter_more(it.pool, it.cursor)) {
        Body *body = *it.cursor;

        if (body->sweep_enabled)
            body_sweep_world(body);
        it.cursor++;
    }
}

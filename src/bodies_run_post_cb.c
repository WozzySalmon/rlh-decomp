/* bodies_run_post_cb 0x1a7668: byte for byte the original's (match_check.py: MATCH, 2026-11-15, since the body
 * pool's walk is the inlined pool iterator: pool and cursor in one stack record, and the last index (count - 1)
 * computed before it is scaled).
 * Calls each body's post-update callback (+0x10) when it has one (verified). */
#include "collision.h"
#include "pool.h"

void bodies_run_post_cb(void)
{
    struct { Pool *pool; Body **cursor; } it;

    it.pool = &body_pool;
    it.cursor = (Body **)POOL_ITEMS(&body_pool);
    while (body_iter_more(it.pool, it.cursor)) {
        Body *body = *it.cursor;

        if (body->post_cb)
            body->post_cb(body);
        it.cursor++;
    }
}

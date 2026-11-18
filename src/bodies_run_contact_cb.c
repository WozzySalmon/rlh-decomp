/* bodies_run_contact_cb 0x1a7470: byte for byte the original's (match_check.py: MATCH, 2026-11-16, the body pool's
 * walk is the inlined pool iterator (pool and cursor in one stack record, the last index (count - 1) computed
 * before it is scaled), as bodies_run_pre_cb and its siblings have it).
 * Calls each body's contact callback (+0x1c) when it has one, its actor moved this
 * update (flags & 0x2000000) and the actor's flags2 bit 8 is clear (verified). */
#include "collision.h"
#include "pool.h"

/* The pool's inlined iterator (verified: the original keeps the pool and the cursor in one stack record, and
 * computes the last index (count - 1) before scaling it). */
static __inline__ int body_iter_more(Pool *pool, Body **cursor)
{
    int last = pool->next - 1;

    return cursor <= (Body **)POOL_ITEMS(pool) + last;
}

void bodies_run_contact_cb(void)
{
    struct { Pool *pool; Body **cursor; } it;

    it.pool = &body_pool;
    it.cursor = (Body **)POOL_ITEMS(&body_pool);
    while (body_iter_more(it.pool, it.cursor)) {
        Body *body = *it.cursor;
        void (*cb)(Body *) = BODY_CONTACT_CB(body);

        if (cb && (body->actor->flags & ACTOR_MOVED) && !(body->actor->flags2 & 8))
            cb(body);
        it.cursor++;
    }
}

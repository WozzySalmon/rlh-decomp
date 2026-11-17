/* bodies_resolve_contacts 0x1a7380: byte for byte the original's (match_check.py: MATCH, 2026-11-17, since the two pool iterators keep their cursors as void ** (the original's pool/cursor store order), with the scaled last index in s0 and the count briefly in v1).
 * body_resolve_contact for every pair of bodies in the pool where both have
 * +0x14 set (verified). */
#include "collision.h"
#include "pool.h"

/* The pool's inlined iterator (verified: the original keeps the pool and the cursor in one stack record, and
 * computes the last index (count - 1) before scaling it). */
static __inline__ int body_iter_more(Pool *pool, Body **cursor, int span)
{
    return cursor <= (Body **)((char *)POOL_ITEMS(pool) + span);
}

void bodies_resolve_contacts(void)
{
    /* The cursors are stored as void **: with this spelling GCC 2.9 emits the pool save before the cursor save
     * and puts the cursor save in the guard's delay slot, as the original does. */
    struct { Pool *pool; void **cursor; } it;
    struct { Pool *pool; void **cursor; } jt;
    register int last asm("$3"); /* nudge: the original keeps the count in v1 until it is scaled into s0 */
    register int span asm("$16"); /* nudge: the original keeps the scaled last index in s0 */

    last = *collision_body_list() - 1;
    span = last * 4;
    it.pool = &body_pool;
    it.cursor = POOL_ITEMS(&body_pool);
    while (it.cursor < (void **)((char *)POOL_ITEMS(it.pool) + span)) {
        if (((Body *)*it.cursor)->in_contact_list) {
            jt.pool = &body_pool;
            jt.cursor = it.cursor + 1;
            if (body_iter_more(jt.pool, (Body **)jt.cursor, span)) {
                do {
                    if (((Body *)*jt.cursor)->in_contact_list)
                        body_resolve_contact((Body *)*it.cursor, (Body *)*jt.cursor);
                    jt.cursor++;
                } while (body_iter_more(jt.pool, (Body **)jt.cursor, span));
            }
        }
        it.cursor++;
    }
}

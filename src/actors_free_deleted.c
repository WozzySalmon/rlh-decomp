/* actors_free_deleted 0x18bf90: byte for byte the original's (match_check.py: MATCH, 2026-12-24, a plain for and a
 * plain while over the iterator, which read the actor under the cursor again at each use).
 * Walks the actor list twice with an iterator (the pool and a cursor into its items): first,
 * forward, drops each actor's owner (+0xa0) when the owner has flag 1 (deleted) set; then, from the end back, frees each
 * actor that has flag 1 set and flag 0x800 clear, on the second call that finds it so: the first only sets 0x20 in flags2
 * (verified: the words; roles inferred). */
#include "actor.h"
#include "pool.h"
#include "save.h"

/* the actor under the cursor, read again at each use, as actor_draw_pass does (verified: the words) */
#define NOW ((Actor *)*it.cursor)
#define END (POOL_ITEMS(it.pool) + *actor_list_count)

void actors_free_deleted(void)
{
    struct { Pool *pool; void **cursor; } it;

    it.pool = &actor_pool;
    for (it.cursor = POOL_ITEMS(it.pool); it.cursor < END; it.cursor++) {
        if (NOW->owner && (NOW->owner->flags & 1))
            NOW->owner = 0;
    }
    it.cursor = END;
    while (it.cursor > POOL_ITEMS(it.pool)) {
        Actor *a;

        it.cursor--;
        a = NOW;
        if (a->flags & 1) {
            if (!(a->flags & 0x800)) {
                if (a->flags2 & 0x20)
                    actor_free(a);
                else
                    a->flags2 |= 0x20;
            }
        }
    }
}

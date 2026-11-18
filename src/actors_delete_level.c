/* actors_delete_level 0x18bed8: byte for byte the original's (match_check.py: MATCH, 2026-11-17, since the guarded
 * do/while, a pool local reloaded each pass before the cursor increment, and an empty asm keeping that reload
 * above the cursor store, which fills both branch-likely delay slots with addiu a0,v1,4).
 * On a level change deletes every actor with no health left (health <= 0) unless
 * flags 0x1000001 mark it kept (inferred meaning, verified code). */
#include "actor.h"
#include "gameplay.h"
#include "pool.h"
#include "save.h"

void actors_delete_level(void)
{
    struct { Pool *pool; Actor **cursor; } it;
    Pool *pool;

    it.pool = &actor_pool;
    it.cursor = (Actor **)POOL_ITEMS(&actor_pool);
    if (it.cursor >= (Actor **)POOL_ITEMS(it.pool) + *actor_list_count)
        return;
    do {
        Actor *a = *it.cursor;
        if (ACTOR_HEALTH(a) <= 0 && !(a->flags & 0x1000001))
            actor_delete(a);
        pool = it.pool;
        it.cursor++;
        /* nudge: hold the pool reload before the cursor store, so both branch delay slots can use addiu. */
        asm volatile("" : : "r"(it.cursor), "r"(pool));
    } while (it.cursor < (Actor **)POOL_ITEMS(pool) + *actor_list_count);
}

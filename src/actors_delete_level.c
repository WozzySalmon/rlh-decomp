/* actors_delete_level 0x18bed8: byte for byte the original's (match_check.py: MATCH, 2026-11-21, since the cursor
 * is kept as void **, the pool items' own type).
 * The void ** cursor gives the pool reload and the cursor store separate alias sets, so the compiler puts the
 * cursor's addiu in both branch-likely delay slots (verified from the words).
 * On a level change deletes every actor with no health left (health <= 0) unless
 * flags 0x1000001 mark it kept (inferred meaning, verified code). */
#include "actor.h"
#include "gameplay.h"
#include "pool.h"
#include "save.h"

void actors_delete_level(void)
{
    struct { Pool *pool; void **cursor; } it;

    it.pool = &actor_pool;
    it.cursor = POOL_ITEMS(&actor_pool);
    if (it.cursor >= POOL_ITEMS(it.pool) + *actor_list_count)
        return;
    do {
        Actor *a = (Actor *)*it.cursor;
        if (ACTOR_HEALTH(a) <= 0 && !(a->flags & 0x1000001))
            actor_delete(a);
        it.cursor++;
    } while (it.cursor < POOL_ITEMS(it.pool) + *actor_list_count);
}

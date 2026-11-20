/* actors_delete_level 0x18bed8: UNCHECKED (match_check.py: NO MATCH, 9 words differ, ours 45 words, original 45;
 * the pool reload and the cursor's addiu are in another order around the loop's branch (ours a plain branch, the
 * original a branch-likely with the addiu in its delay slot); 2026-11-20: was a forced match, its empty asm
 * dropped by the owner's rule of 2026-11-19). The forced match's notes: the guarded do/while, a pool local
 * reloaded each pass before the cursor increment, and an empty asm keeping that reload above the cursor store,
 * which fills both branch-likely delay slots with addiu a0,v1,4.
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
    } while (it.cursor < (Actor **)POOL_ITEMS(pool) + *actor_list_count);
}

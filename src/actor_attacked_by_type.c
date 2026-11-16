/* actor_attacked_by_type 0x18f8c0: UNCHECKED (match_check.py: NO MATCH, 7 words differ, ours 57 words, original
 * 57; the same instructions and blocks, but in the loop body's tail ours reloads it.pool into a1 before the cursor
 * increment where the original increments first and loads the pool after it, which moves the cursor store and the
 * count/items loads by one slot).
 * Sends message 0x5b (sender `actor`, data a stack word set to 0) to each actor in the actor list whose type
 * (+0x24) equals `type`, in turn, until the word it answers with is nonzero; returns that answer, or 0 (verified
 * from the disassembly; the port's notes call it a state query). The walk is the inlined pool iterator (pool and
 * cursor kept in one stack struct, the answer word at sp+0x10). The loop condition tests the cursor first and the
 * answer second, as the original's two branches at the bottom do (verified). The answer is declared `void *` (a
 * 32-bit word the message handler writes through the data argument) because that is what gives the original's
 * register, a3 (verified: with an `int` GCC keeps the cached answer in a2 and the count pointer in a3, the other
 * way round from the original). */
#include "actor_update.h"
#include "pool.h"
#include "save.h"

int actor_attacked_by_type(Actor *actor, int type)
{
    struct { Pool *pool; Actor **cursor; } it;
    void *answer;

    answer = 0;
    it.pool = &actor_pool;
    it.cursor = (Actor **)POOL_ITEMS(&actor_pool);
    while (it.cursor < (Actor **)POOL_ITEMS(it.pool) + *actor_list_count && answer == 0) {
        Actor *target = *it.cursor;

        if (target->type == type)
            actor_send_message(target, actor, 0x5b, (int)&answer, 0);
        it.cursor++;
    }
    return (int)answer;
}

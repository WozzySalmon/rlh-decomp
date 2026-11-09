/* actor_attacked_by_type 0x18f8c0: UNCHECKED (match_check.py: NO MATCH, 34 words differ, ours 54 words, original 57; same body, but the original keeps the
 * result in a3 and the count pointer in a2, tests the first iteration separately, and sets the result to 0 on both exits).
 * Sends message 0x5b (sender `actor`, data a stack word set to 0) to each actor in the actor list whose type
 * (+0x24) equals `type`, in turn, until one leaves the word nonzero; returns that answer, or 0 (verified from the
 * disassembly; the port's notes call it a state query). The walk is the inlined pool iterator (pool and cursor
 * kept in a stack struct). */
#include "actor_update.h"
#include "pool.h"
#include "save.h"

int actor_attacked_by_type(Actor *actor, int type)
{
    struct { Pool *pool; Actor **cursor; } it;
    int answer;
    int result;

    answer = 0;
    it.pool = &actor_pool;
    it.cursor = (Actor **)POOL_ITEMS(&actor_pool);
    result = 0;
    while (it.cursor < (Actor **)POOL_ITEMS(it.pool) + *actor_list_count && result == 0) {
        Actor *target = *it.cursor;

        if (target->type == type) {
            actor_send_message(target, actor, 0x5b, (int)&answer, 0);
            result = answer;
        }
        it.cursor++;
    }
    return result;
}

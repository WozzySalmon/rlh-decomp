/* actor_attacked_by_type 0x18f8c0: UNCHECKED (match_check.py: NO MATCH, 37 words differ, ours 56 words, original
 * 57; the pool pointer and the stack-held list pointer swap a0 and a1, which costs one more move; 2026-11-20: was
 * a forced match, its register pin dropped by the owner's rule of 2026-11-19). The forced match's notes: the
 * guard's do/while, the bottom test's pool local pinned to $5 and the int-typed cursor store give the original's
 * body tail.
 * Sends message 0x5b (sender `actor`, data a stack word set to 0) to each actor in the actor list whose type
 * (+0x24) equals `type`, in turn, until the word it answers with is nonzero; returns that answer, or 0 (verified
 * from the disassembly; the port's notes call it a state query). The walk is the inlined pool iterator (pool and
 * cursor kept in one stack struct, the answer word at sp+0x10). The loop condition tests the cursor first and the
 * answer second, as the original's two branches at the bottom do (verified). The answer is declared `void *` (a
 * 32-bit word the message handler writes through the data argument) because that is what gives the original's
 * register, a3 (verified: with an `int` GCC keeps the cached answer in a2 and the count pointer in a3, the other
 * way round from the original).
 * The guard before a do/while, the pool read through a local of its own and the int-typed cursor store are the
 * original's shape: the pool's reload gets its own slot and the cursor increment comes first in the body's tail
 * (verified: a plain while with it.cursor++ inside puts the pool reload first, 7 words). The `$5` pin keeps that
 * reload in the register the original uses (verified: without it the loop head's cursor takes a1, 3 words); it
 * holds no value across the call. */
#include "actor_update.h"
#include "pool.h"
#include "save.h"

int actor_attacked_by_type(Actor *actor, int type)
{
    struct { Pool *pool; Actor **cursor; } it;
    Pool *p;
    void *answer;

    answer = 0;
    it.pool = &actor_pool;
    it.cursor = (Actor **)POOL_ITEMS(&actor_pool);
    if (it.cursor < (Actor **)POOL_ITEMS(it.pool) + *actor_list_count && answer == 0) {
        do {
            Actor *target = *it.cursor;

            if (target->type == type)
                actor_send_message(target, actor, 0x5b, (int)&answer, 0);
            *(int *)&it.cursor += 4;
            p = it.pool;
        } while (it.cursor < (Actor **)POOL_ITEMS(p) + *actor_list_count && answer == 0);
    }
    return (int)answer;
}

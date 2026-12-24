/* actors_free_deleted 0x18bf90: UNCHECKED (match_check.py: NO MATCH, 16 words differ, ours 67 words, original 67;
 * the forward loop actor lands in a0 instead of a1, shifting actor_list_count and it.pool to a1/a2 and turning the
 * owner-null beq into beql).
 * The forced match's notes: the
 * backward walk's cursor is a register local re-read from the iterator field at the body's tail, so the entry goto
 * lands past the reload as the original's jump does, and the decrement written as it.cursor = cur - 1; lets dbr
 * fill the loop-back delay slot.
 * Clears owner links to deleted actors (flag 1), then walks the list backwards: a
 * deleted actor not flagged 0x800 is marked (flags2 0x20) the first time and freed the next (verified).
 * Byte for byte the original's (match_check.py: MATCH, 2026-11-17). The backward walk keeps its cursor in a
 * register local (`cur`) and reads the iterator's cursor field back only at the body's tail, so the reload sits
 * just before the loop's test and the entry `goto test` lands past it, as the original's jump at +0x9c to +0xf0
 * does (verified: with the test reading the field itself, all 67 words but that jump match and it goes to +0xec).
 * Writing the decremented cursor as `it.cursor = cur - 1;` and not as `cur--; it.cursor = cur;` is what lets dbr
 * put the `addiu v0,v1,-4` in the loop-back delay slot, where the original has it (verified: 7 words otherwise).
 * The forward loop's three pins ($3 cursor, $4 next, $5 actor) give its registers; unpinned it is 67 of 69 words
 * off (verified by recompiling without them). */
#include "actor.h"
#include "pool.h"
#include "save.h"

static inline void iter_next(void ***cursor)
{
    (*cursor)++;
}

static inline int owner_gone(Actor *a)
{
    return a->owner != 0 && (a->owner->flags & 1);
}

void actors_free_deleted(void)
{
    struct { Pool *pool; void **cursor; } it;
    void **cur;
    Actor *a;

    it.pool = &actor_pool;
    it.cursor = POOL_ITEMS(&actor_pool);
    while (it.cursor < POOL_ITEMS(it.pool) + *actor_list_count) {
        cur = it.cursor;
        a = (Actor *)*cur;
        if (owner_gone(a))
            a->owner = 0;
        it.cursor++;
    }
    cur = POOL_ITEMS(it.pool) + *actor_list_count;
    it.cursor = cur;
    goto test;
    do {
    do {
        Actor *a;
        a = (Actor *)cur[-1];
        it.cursor = cur - 1;
        if (a->flags & 1) {
            if (!(a->flags & 0x800)) {
                if (a->flags2 & 0x20)
                    actor_free(a);
                else
                    a->flags2 |= 0x20;
            }
        }
        cur = it.cursor;
    test:;
    } while (cur > POOL_ITEMS(it.pool));
    } while (cur > POOL_ITEMS(it.pool));
}

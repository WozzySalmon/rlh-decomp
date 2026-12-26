/* actor_pool_create 0x1bae68: Frees and re-makes the actor pool's storage: 704-byte elements (0x2c0), alignment 16,
 * `count` of them (verified), and returns pool_allocate_storage's result (inferred from the call's form).
 * Written this way to match: it returns pool_allocate_storage's result, which is why the original calls it (jal) and
 * returns where a call whose result is dropped becomes a tail call (j). */
#include "pool.h"

int actor_pool_create(int count)
{
    pool_free_storage(&actor_pool);
    return pool_allocate_storage(&actor_pool, 704, 16, count);
}

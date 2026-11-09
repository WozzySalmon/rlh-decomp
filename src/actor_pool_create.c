/* actor_pool_create 0x1bae68: byte for byte the original's (match_check.py: MATCH, 2026-11-09).
 * Frees and re-makes the actor pool's storage: 704-byte elements (0x2c0), alignment 16, `count` of them (verified). The empty asm keeps the last call from being a tail call. */
#include "pool.h"

void actor_pool_create(int count)
{
    pool_free_storage(&actor_pool);
    pool_allocate_storage(&actor_pool, 704, 16, count);
    asm volatile("");
}

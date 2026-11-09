/* pools_init_all 0x1bad30: byte for byte the original's (match_check.py: MATCH, 2026-11-09).
 * Names the actor pool "ACTOR", creates it for 600 actors, names the body pool "CollisionObject" and gives it 150 elements of 352 bytes at alignment 16 (verified). The trailing empty asm stops the last call becoming a tail call (the original keeps its return). */
#include "pool.h"
#include "game_init.h"

void pools_init_all(void)
{
    actor_pool_set_name("ACTOR");
    actor_pool_create(600);
    body_pool_set_name("CollisionObject");
    pool_free_storage(&body_pool);
    pool_allocate_storage(&body_pool, 352, 16, 150);
    asm volatile("");
}

/* pools_init_all 0x1bad30: Names the actor pool "ACTOR", creates it for 600 actors, names the body pool
 * "CollisionObject" and gives it 150 elements of 352 bytes at alignment 16 (verified), and returns whether the body
 * pool's storage was made (inferred from the call's form).
 * Written this way to match: it returns the last pool_allocate_storage's result, which is why the original calls it
 * (jal) and returns where a call whose result is dropped becomes a tail call (j). */
#include "pool.h"
#include "game_init.h"

int pools_init_all(void)
{
    actor_pool_set_name("ACTOR");
    actor_pool_create(600);
    body_pool_set_name("CollisionObject");
    pool_free_storage(&body_pool);
    return pool_allocate_storage(&body_pool, 352, 16, 150);
}

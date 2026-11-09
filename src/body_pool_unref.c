/* body_pool_unref 0x195538: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Static destructor (the port's notes): drops the body pool's and then the actor pool's reference count, and
 * destroys each pool (flags 2) when its count reaches zero (verified from the disassembly). */
#include "pool.h"

OWN(0x411460, int body_pool_refs);    /* pool.h names them */
OWN(0x411464, int actor_pool_refs);

void body_pool_unref(void)
{
    if (--body_pool_refs == 0)
        pool_destroy(&body_pool, 2);
    if (--actor_pool_refs == 0)
        pool_destroy(&actor_pool, 2);
}

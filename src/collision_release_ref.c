/* collision_release_ref 0x1a9668: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Static destructor (the port's notes): drops the body pool's reference count and destroys the pool (flags 2) when it reaches zero
 * (verified from the disassembly). The count is this file's own gp-relative word. */
#include "collision.h"
#include "pool.h"

OWN(0x411460, int body_pool_refs);    /* pool.h names it */

void collision_release_ref(void)
{
    if (--body_pool_refs == 0)
        pool_destroy(&body_pool, 2);
}

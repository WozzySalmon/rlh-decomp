/* body_pool_release 0x195528: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Returns a body to the body pool. */
#include "pool.h"

void body_pool_release(void *body)
{
    pool_release(&body_pool, body);
}

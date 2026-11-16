/* body_pool_take 0x195698: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Takes a free body slot from the body pool. */
#include "pool.h"

void *body_pool_take(void)
{
    return pool_take(&body_pool);
}

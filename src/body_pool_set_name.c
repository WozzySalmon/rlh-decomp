/* body_pool_set_name 0x1baeb8: byte for byte the original's (match_check.py: MATCH, 2026-11-09).
 * Names the body pool (verified). */
#include "pool.h"

void body_pool_set_name(const char *name)
{
    pool_set_name(&body_pool, name);
}

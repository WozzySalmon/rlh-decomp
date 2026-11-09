/* pool_set_refill_callback 0x1ba910: byte for byte the original's (match_check.py: MATCH, 2026-11-09).
 * Stores the refill routine in the pool's first word (verified). */
#include "pool.h"

void pool_set_refill_callback(Pool *pool, void (*refill)(int))
{
    pool->refill = refill;
}

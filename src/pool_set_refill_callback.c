/* pool_set_refill_callback 0x1ba910: Stores the refill routine in the pool's first word (verified). */
#include "pool.h"

void pool_set_refill_callback(Pool *pool, void (*refill)(int))
{
    pool->refill = refill;
}

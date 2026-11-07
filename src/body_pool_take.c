/* body_pool_take 0x195698: takes a free body slot from the body pool. */
#include "pool.h"

void *body_pool_take(void)
{
    return pool_take(&body_pool);
}

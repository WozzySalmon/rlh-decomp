/* body_pool_release 0x195528: returns a body to the body pool. */
#include "pool.h"

void body_pool_release(void *body)
{
    pool_release(&body_pool, body);
}

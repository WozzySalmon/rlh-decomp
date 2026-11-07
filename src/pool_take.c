/* pool_take 0x1babd8: hands out the next free element of a pool, calling its refill routine first when all are out; 0 if none. */
#include "pool.h"

void *pool_take(Pool *pool)
{
    int next;
    void *element;

    if (pool->count == 0)
        return 0;
    next = pool->next;
    if (!(next < pool->count)) {
        if (pool->refill == 0)
            return 0;
        pool->refill(next);
        if (pool->count <= 0)
            return 0;
        next = pool->next;
        if (!(next < pool->count))
            return 0;
    }
    element = pool->items[next];
    pool->next = next + 1;
    return element;
}

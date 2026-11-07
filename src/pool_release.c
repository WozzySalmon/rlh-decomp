/* pool_release 0x1bac60: takes an element back into the pool (swapping it with the last one handed out); 1 on success, 0 if it is not a handed-out element of the pool. */
#include "pool.h"

int pool_release(Pool *pool, void *element)
{
    int count = pool->count;
    int header_size;
    int offset;
    int index;
    int *header;
    int slot;
    int last;
    void **items;

    if (count == 0)
        return 0;
    header_size = pool->header_size;
    header = (int *)((char *)element - header_size);
    offset = (int)header - pool->records;
    index = offset / pool->stride;
    if (index < 0 || !(index < count) || offset % pool->stride != 0)
        return 0;
    if (!(*header < pool->next))
        return 0;
    last = pool->next - 1;
    pool->next = last;
    slot = *header;
    if (slot < last) {
        items = pool->items;
        items[slot] = items[last];
        items[last] = element;
        *(int *)((char *)items[slot] - header_size) = slot;
        *(int *)((char *)items[pool->next] - pool->header_size) = pool->next;
    }
    return 1;
}

/* pool_release 0x1bac60: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the quotient and
 * remainder are both computed before the tests from one division, so combine merges them into the original's
 * single div with mflo/mfhi, and the index tests share one return-0 block while the remainder test has its own).
 * Takes an element back into the pool (swapping it with the last one handed out); 1 on success, 0 if it is not a handed-out element of the pool.
 * The quotient and the remainder are both taken before the tests, from one division (the original's single div and its mflo/mfhi), and the two index tests share one return while the remainder has its own (verified: the original's two return-0 blocks). */
#include "pool.h"

int pool_release(Pool *pool, void *element)
{
    int count = pool->count;
    int header_size;
    int offset;
    int index;
    int remainder;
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
    remainder = offset % pool->stride;
    if (index < 0 || !(index < count))
        return 0;
    if (remainder != 0)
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

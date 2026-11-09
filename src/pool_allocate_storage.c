/* pool_allocate_storage 0x1ba9f8: byte for byte the original's (match_check.py: MATCH, 2026-11-09).
 * Gives an empty pool storage for `count` elements of `element_size` bytes: with an alignment, the size and the 4-byte header are each padded up to it; the stride is size + header, the memory (records and the items array after them) is allocated in layer 2 (aligned if asked) and the free list built. Returns 1, or 0 for a zero size or count, a pool that already has storage, or no memory (verified). */
#include "pool.h"
#include "mem.h"

int pool_allocate_storage(Pool *pool, int element_size, int align, int count)
{
    int total;
    int bytes;
    char *storage;

    if (element_size == 0 || count == 0 || pool->records != 0)
        return 0;
    pool->count = count;
    pool->align = align;
    pool->element_size = element_size;
    pool->header_size = 4;
    if (align != 0) {
        pool->element_size = element_size + (align - element_size % align) % align;
        pool->header_size = 4 + (align - 4 % align) % align;
    }
    pool->stride = pool->element_size + pool->header_size;
    bytes = pool->stride * pool->count;
    total = bytes + pool->count * 4;
    mem_layer_push(2, 0);
    if (pool->align != 0)
        storage = mem_alloc_aligned_tracked(pool->align, total);
    else
        storage = mem_alloc_tracked(total);
    mem_layer_pop(2);
    if (storage == 0) {
        pool_free_storage(pool);
        return 0;
    }
    pool->records = (int)storage;
    pool->items = (void **)(storage + bytes);
    pool_build_free_list(pool);
    return 1;
}

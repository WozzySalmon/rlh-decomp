/* mem_heap_alloc_zeroed 0x1bb0a0: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Allocates size zeroed bytes from a heap at the alignment; 0 if none fits. */
#include "mem.h"

void *mem_heap_alloc_zeroed(MemBlock *heap, unsigned int size, int align)
{
    void *result = 0;
    MemBlock *block;

    mem_in_alloc = 1;
    block = mem_find_free_block(heap, size, align, 0);
    if (block) {
        result = mem_block_claim(block, size, 0);
        memset(result, 0, size);
    }
    mem_in_alloc = 0;
    return result;
}

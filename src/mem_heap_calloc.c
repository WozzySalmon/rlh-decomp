/* mem_heap_calloc 0x1bb298: byte for byte the original's (match_check.py: MATCH, 2026-11-09).
 * Zeroed, 16-aligned block of count * size bytes from a heap, with mem_in_alloc set around it (verified; mem_heap_alloc_zeroed clears it again itself). */
#include "mem.h"

void *mem_heap_calloc(MemBlock *heap, unsigned int count, unsigned int size)
{
    void *result;

    mem_in_alloc = 1;
    result = mem_heap_alloc_zeroed(heap, count * size, 16);
    mem_in_alloc = 0;
    return result;
}

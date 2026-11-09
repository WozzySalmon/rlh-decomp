/* mem_heap_init 0x1baec8: byte for byte the original's (match_check.py: MATCH, 2026-11-09).
 * Makes a heap header one free block of `size` bytes (no neighbours, no payload) and sets the word at 0x365064 (stream_buffer_per_level in stream.h; the original writes 1 here, role of this write open) (verified: the stores). The stores are in the order prev, next, size, data, flag (the scheduler moves them otherwise). */
#include "mem.h"
#include "stream.h"

void mem_heap_init(MemBlock *heap, unsigned int size)
{
    heap->prev = 0;
    heap->next = 0;
    heap->size = size;
    heap->data = 0;
    stream_buffer_per_level = 1;
}

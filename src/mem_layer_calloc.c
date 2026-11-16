/* mem_layer_calloc 0x1bb4b0: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * allocates a zeroed array from a layer's heap. */
#include "mem.h"

void *mem_layer_calloc(int layer, unsigned int count, unsigned int size)
{
    return mem_heap_calloc(mem_state.heaps[layer], count, size);
}

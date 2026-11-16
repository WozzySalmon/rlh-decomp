/* mem_layer_realloc 0x1bb480: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * resizes a block in a layer's heap. */
#include "mem.h"

void *mem_layer_realloc(int layer, void *pointer, unsigned int size)
{
    return mem_heap_realloc(mem_state.heaps[layer], pointer, size);
}

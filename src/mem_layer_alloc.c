/* mem_layer_alloc 0x1bb420: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Allocates zeroed memory from a layer's heap (alignment 64 for layer 1). */
#include "mem.h"

void *mem_layer_alloc(int layer, unsigned int size, int align)
{
    if (layer == 1)
        align = 64;
    return mem_heap_alloc_zeroed(mem_state.heaps[layer], size, align);
}

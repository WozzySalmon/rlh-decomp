/* mem_calloc_tracked 0x1bb9d8: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * allocates a zeroed array from the current layer (layer 0 if that fails) and tracks it. */
#include "mem.h"

void *mem_calloc_tracked(int count, int size)
{
    void *block = 0;
    int layer = mem_current_layer;

    if (layer == 6) {
        block = mem_main_heap_calloc(count, size);
    } else if (mem_state.heaps[layer]) {
        block = mem_layer_calloc(layer, count, size);
    }
    if (block == 0) {
        block = mem_layer_calloc(0, count, size);
        mem_state.fallback_total += count * size;
    }
    mem_tracking_add((unsigned int)block, count * size, mem_current_layer);
    return block;
}

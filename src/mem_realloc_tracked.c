/* mem_realloc_tracked 0x1bb8e8: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * resizes a tracked allocation. */
#include "mem.h"

void *mem_realloc_tracked(void *block, int size)
{
    void *result;
    int layer = mem_current_layer;

    if (block)
        layer = mem_tracking_remove((unsigned int)block);
    result = 0;
    if (mem_current_layer == 6) {
        result = mem_main_heap_realloc(block, size);
    } else if (mem_state.heaps[layer]) {
        result = mem_layer_realloc(layer, block, size);
    }
    if (result == 0) {
        result = mem_layer_realloc(0, block, size);
        mem_state.fallback_total += size;
    }
    mem_tracking_add((unsigned int)result, size, mem_current_layer);
    return result;
}

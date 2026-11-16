/* mem_alloc_tracked 0x1bb7c8: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Allocates 16-aligned memory from the current layer (layer 0 if that fails) and records it in the tracking table.
 */
#include "mem.h"

void *mem_alloc_tracked(int size)
{
    void *block = 0;
    int layer = mem_current_layer;

    if (layer == 6) {
        block = mem_main_heap_alloc(size, 16);
    } else if (mem_state.heaps[layer]) {
        block = mem_layer_alloc(layer, size, 16);
    }
    if (block == 0) {
        block = mem_layer_alloc(0, size, 16);
        mem_state.fallback_total += size;
    }
    mem_tracking_add((unsigned int)block, size, mem_current_layer);
    return block;
}

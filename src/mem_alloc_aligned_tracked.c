/* mem_alloc_aligned_tracked 0x1bbab0: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * allocates from the current layer with an alignment (the first argument) (layer 0 if that fails) and tracks it.
 */
#include "mem.h"

void *mem_alloc_aligned_tracked(int align, int size)
{
    void *block = 0;
    int layer = mem_current_layer;

    if (layer == 6) {
        block = mem_main_heap_alloc(size, align);
    } else if (mem_state.heaps[layer]) {
        block = mem_layer_alloc(layer, size, align);
    }
    if (block == 0) {
        block = mem_layer_alloc(0, size, align);
        mem_state.fallback_total += size;
    }
    if (mem_state.table)
        mem_tracking_add((unsigned int)block, size, mem_current_layer);
    return block;
}

/* mem_layer_destroy 0x1bb3d8: byte for byte the original's (match_check.py: MATCH, 2026-11-09).
 * Frees the layer's heap if it has one and clears the slot (verified). */
#include "mem.h"

void mem_layer_destroy(int layer)
{
    if (mem_state.heaps[layer]) {
        mem_heap_free_checked(mem_state.heaps[layer]);
        mem_state.heaps[layer] = 0;
    }
}

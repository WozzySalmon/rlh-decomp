/* mem_layer_create 0x1bb380: byte for byte the original's (match_check.py: MATCH, 2026-11-09).
 * Allocates the layer's heap from the main heap, 64-aligned for layer 1 and at `align` otherwise, stores it in mem_state.heaps[layer] and returns it (verified). */
#include "mem.h"

MemBlock *mem_layer_create(int layer, unsigned int size, int align)
{
    MemBlock *heap = mem_heap_alloc_zeroed(mem_state.main_heap, size, layer == 1 ? 64 : align);

    mem_state.heaps[layer] = heap;
    return heap;
}

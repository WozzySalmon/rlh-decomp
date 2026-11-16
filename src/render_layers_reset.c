/* render_layers_reset 0x1bc980: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * frees the texture memory and makes layer 8 again with `size` bytes (inferred from the words). Frees the shared
 * block's chain if there is one, otherwise the chain and layer of each of 8..12 (layer 7 is kept); then layer 8's
 * heap is created 64-aligned and remembered in render_layer_8_heap. */
#include "mem.h"

MemBlock *render_layers_reset(int size)
{
    MemState *state = &mem_state;
    int i;
    MemBlock *heap;

    if (state->texture_heap) {
        render_free_texture_chain((MemBlock *)state->texture_heap->data);
    } else {
        for (i = 7; i < 13; i++) {
            if (i != 7) {
                if (state->heaps[i]) {
                    render_free_texture_chain(state->heaps[i]);
                    mem_layer_destroy(i);
                }
                state->heaps[i] = 0;
            }
        }
    }
    heap = mem_layer_create(8, size, 64);
    render_layer_8_heap = heap;
    return heap;
}

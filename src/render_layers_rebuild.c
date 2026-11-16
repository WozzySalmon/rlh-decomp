/* render_layers_rebuild 0x1bca38: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * recreates the texture layers (inferred from the words). Frees layer 8's heap if render_layers_reset made one;
 * unless the shared 32 MB block is in use, each of layers 8..12 (7 is kept) with a size in heap_state gets a heap
 * of 16-aligned memory and mem_heap_init, a size of 0 leaves the layer empty, and its peak is cleared. */
#include "mem.h"

void render_layers_rebuild(void)
{
    MemState *state;
    int i;
    int size;

    if (render_layer_8_heap)
        mem_layer_free(render_layer_8_heap);
    state = &mem_state;
    if (state->texture_heap == 0) {
        for (i = 7; i < 13; i++) {
            if (i != 7) {
                size = heap_state[i];
                if (size) {
                    state->heaps[i] = mem_layer_create(i, size, 16);
                    mem_heap_init(state->heaps[i], size);
                } else {
                    mem_state.heaps[i] = 0;
                }
                state->peak[i] = 0;
            }
        }
    }
}

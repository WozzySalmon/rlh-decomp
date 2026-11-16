/* render_layers_free 0x1bc8c8: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * frees the level's texture memory (inferred from the words). With the shared 32 MB block (mem_state.texture_heap)
 * it frees that block's chain, releases the block, clears the heap pointers of layers 7..12 and the block pointer;
 * otherwise it frees each of layers 7..12's chain and destroys the layer if it has a heap, clearing its heap
 * pointer and bytes in use. */
#include "mem.h"

void render_layers_free(void)
{
    MemState *state = &mem_state;
    int i;
    int n;
    MemBlock **heap;

    if (state->texture_heap) {
        render_free_texture_chain((MemBlock *)state->texture_heap->data);
        mem_block_release(state->texture_heap);
        heap = &state->heaps[7];
        for (n = 5; n >= 0; n--)
            *heap++ = 0;
        mem_state.texture_heap = 0;
    } else {
        for (i = 7; i < 13; i++) {
            if (mem_state.heaps[i]) {
                render_free_texture_chain(mem_state.heaps[i]);
                mem_layer_destroy(i);
            }
            mem_state.heaps[i] = 0;
            mem_state.used[i] = 0;
        }
    }
}

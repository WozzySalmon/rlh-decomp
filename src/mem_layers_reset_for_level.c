/* mem_layers_reset_for_level 0x1bbd68: UNCHECKED (match_check.py: NO MATCH, 5 words differ, ours 112 words, original 112, from +0x160; in the texture-area loop the original reads texture_heap->data before its heap_state[i] = 0 store and advances the heap_state cursor after the heaps[i] store, ours the other way round; the two high-water stores are split around the closing debug_printf, as the original's words have them: count_peak is stored before the call (in its delay slot) and high_water after it). gives layers 7..12 their sizes for a level (inferred from the words). With the level's size table (level_sizes[7..12], each x1000) and the heap ready, it creates each layer's heap from the main heap (reporting a failure with debug_printf) or leaves a layer of size 0 empty. Without either it instead reuses the 32 MB texture area: first use finds and claims it in the main heap, later uses free its texture chain, and layers 7..12 all point at it with size 0. Last, resets the high-water marks. */
#include "mem.h"
#include "system.h"

OWN(0x4104d8, int mem_layer_debug_size);   /* the last printed argument of the "no mem" message (open: only read here) */

void mem_layers_reset_for_level(const int *level_sizes)
{
    int i;
    int size;
    MemState *state = &mem_state;

    if (level_sizes && *(int *)state->unknown_13c) {
        MemBlock **heap = &state->heaps[7];

        for (i = 7; i < 13; heap++, i++) {
            size = level_sizes[i] * 1000;
            heap_state[i] = size;
            if (size) {
                *heap = mem_layer_create(i, size, 16);

                if (*heap == 0)
                    debug_printf("no mem-i: %i, bsize: %i, size: %i", i, size, mem_layer_debug_size);
                mem_heap_init(*heap, size);
            } else {
                *heap = 0;
            }
            ((unsigned int *)heap)[39] = 0;
        }
    } else {
        if (mem_state.texture_heap == 0) {
            mem_state.texture_heap = mem_find_free_block(mem_state.main_heap, 0x2000000, 16, 0);
            mem_block_claim(mem_state.texture_heap, 0x2000000, 0);
            mem_heap_init((MemBlock *)mem_state.texture_heap->data, 0x2000000);
        } else {
            render_free_texture_chain((MemBlock *)mem_state.texture_heap->data);
        }
        for (i = 7; i < 13; i++) {
            mem_state.heaps[i] = (MemBlock *)mem_state.texture_heap->data;
            mem_state.peak[i] = heap_state[i] = 0;
        }
    }
    mem_state.count_peak = 0;
    debug_printf("Resetting high water.");
    mem_state.high_water = 0;
}

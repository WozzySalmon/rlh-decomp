/* mem_system_init 0x1bbc10: UNCHECKED (match_check.py: NO MATCH, 59 words differ, ours 83 words, original 86; the same calls and stores in the same order, but the registers differ (the state pointer, the flag, the loop counters) and the original keeps a copy of the state pointer for the loop). sets up the allocator at start-up (inferred from the words): clears mem_state, counts the tracking hash's shift, probes the largest heap, memaligns it and makes it the main heap (also layer 0's, and the word at +0x0c), then, when asked, gives each of layers 0..6 its heap_state[] size (a size of 0 shares the main heap), and last allocates, records and clears the 0x34bc0-byte tracking table. */
#include "mem.h"
#include "system.h"

OWN(0x4104d0, int mem_hash_shift);   /* mem.h names it */

void mem_system_init(int create_layers)
{
    unsigned int n;
    int i;
    MemState *state;
    MemBlock *block;

    memset(&mem_state, 0, 328);
    n = 18000;
    do {
        mem_hash_shift++;
        n >>= 1;
    } while (n > 256);
    state = &mem_state;
    ((unsigned int *)state)[2] = mem_probe_largest_heap_size();
    block = memalign(64, ((unsigned int *)state)[2] - 16384);
    ((unsigned int *)state)[1] = (unsigned int)block;
    state->main_heap = block;
    mem_heap_init(block, ((unsigned int *)state)[2] - 16384);
    state->total_used = ((unsigned int *)state)[1];
    if (create_layers) {
        unsigned int *peak = &state->peak[0];
        int *sizes = &heap_state[0];

        for (i = 0; i < 7; i++, peak++, sizes++) {
            if (*sizes) {
                ((MemBlock **)peak)[-39] = mem_layer_create(i, *sizes, 16);
                mem_heap_init(((MemBlock **)peak)[-39], *sizes);
            } else {
                ((MemBlock **)peak)[-39] = state->main_heap;
            }
            *peak = 0;
        }
    }
    mem_state.table = mem_alloc_aligned_tracked(64, 0x34bc0);
    mem_tracking_add((unsigned int)mem_state.table, 0x34bc0, 0);
    memset(mem_state.table, 0, 0x34bc0);
}

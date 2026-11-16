/* mem_layer_push 0x1bc7f0: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Makes a layer current for allocations, pushing the old one (a positive layer's counter is cleared); returns the
 * layer's bytes in use (verified: lw v0,0x10 in the delay slot; the draw pass's callers read it). */
#include "mem.h"

unsigned int mem_layer_push(int layer, int a1)
{
    int old = mem_current_layer;
    int depth = mem_state.stack_depth;

    mem_current_layer = layer;
    mem_state.layer_stack[depth] = old;
    mem_state.stack_depth = depth + 1;
    if (layer > 0)
        mem_state.layer_counter[layer] = 0;
    return mem_state.used[layer];
}

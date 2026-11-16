/* mem_layer_pop 0x1bc848: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Pops the layer stack back into the current layer; returns `layer`'s bytes in use (verified: lw v0,0x10 of the
 * argument's slot). */
#include "mem.h"

unsigned int mem_layer_pop(int layer)
{
    int depth = mem_state.stack_depth - 1;

    mem_state.stack_depth = depth;
    mem_current_layer = mem_state.layer_stack[depth];
    return mem_state.used[layer];
}

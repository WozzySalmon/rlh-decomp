/* mem_layer_push 0x1bc7f0: makes a layer current for allocations, pushing the old one (a positive layer's counter is cleared). The original also returns the layer's bytes in use; no caller uses it. */
#include "mem.h"

void mem_layer_push(int layer, int a1)
{
    int old = mem_current_layer;
    int depth = mem_state.stack_depth;

    mem_current_layer = layer;
    mem_state.layer_stack[depth] = old;
    mem_state.stack_depth = depth + 1;
    if (layer > 0)
        mem_state.layer_counter[layer] = 0;
}

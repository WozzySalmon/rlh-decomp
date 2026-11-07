/* mem_layer_pop 0x1bc848: pops the layer stack back into the current layer. */
#include "mem.h"

void mem_layer_pop(int layer)
{
    int depth = mem_state.stack_depth - 1;

    mem_state.stack_depth = depth;
    mem_current_layer = mem_state.layer_stack[depth];
}

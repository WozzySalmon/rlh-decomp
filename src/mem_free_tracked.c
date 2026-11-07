/* mem_free_tracked 0x1bb888: removes a pointer from the tracking table and frees it from the main heap (layer 6) or its layer; untracked pointers are left alone. */
#include "mem.h"

void mem_free_tracked(void *block)
{
    int layer;

    if (block) {
        layer = mem_tracking_remove((unsigned int)block);
        if (layer == 6) {
            mem_main_heap_free(block);
        } else if (layer != 13) {
            mem_layer_free(block);
        }
    }
}

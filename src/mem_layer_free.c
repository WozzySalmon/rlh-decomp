/* mem_layer_free 0x1bb460: frees a block through the checked heap free (the layer is not needed). */
#include "mem.h"

void *mem_layer_free(void *pointer)
{
    return mem_heap_free_checked(pointer);
}

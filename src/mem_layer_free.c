/* mem_layer_free 0x1bb460: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Frees a block through the checked heap free (the layer is not needed). */
#include "mem.h"

void *mem_layer_free(void *pointer)
{
    return mem_heap_free_checked(pointer);
}

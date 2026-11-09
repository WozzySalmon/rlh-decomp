/* level_alloc 0x1adaa0: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Allocates `size` bytes from the tracked allocator with memory layer 0 pushed, then pops it (verified from the words; the layer's role inferred). */
#include "level.h"
#include "mem.h"

void *level_alloc(int size)
{
    void *block;

    mem_layer_push(0, 0);
    block = mem_alloc_tracked(size);
    mem_layer_pop(0);
    return block;
}

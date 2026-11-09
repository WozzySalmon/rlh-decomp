/* level_free 0x1adae8: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Frees a tracked block with memory layer 0 pushed, then pops it (verified from the words; the layer's role inferred). */
#include "level.h"
#include "mem.h"
#include "save.h"

void level_free(void *block)
{
    mem_layer_push(0, 0);
    mem_free_tracked(block);
    mem_layer_pop(0);
}

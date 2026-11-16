/* mem_free_any 0x1ae3d8: byte for byte the original's (match_check.py: MATCH, 2026-11-11, written).
 * Frees a block through mem_free_tracked (verified from the words: a tail call). */
#include "mem.h"
#include "save.h"

void mem_free_any(void *pointer)
{
    mem_free_tracked(pointer);
}

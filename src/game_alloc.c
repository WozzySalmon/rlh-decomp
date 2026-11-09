/* game_alloc 0x1ae3b8: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * A thin wrapper over mem_alloc_tracked for game objects (verified from the words). */
#include "screen.h"
#include "mem.h"

void *game_alloc(int size)
{
    return mem_alloc_tracked(size);
}

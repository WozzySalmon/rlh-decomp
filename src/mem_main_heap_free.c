/* mem_main_heap_free 0x1bb300: byte for byte the original's (match_check.py: MATCH, 2026-11-09).
 * Frees through mem_heap_free_checked and drops its result (verified). The original is a plain call, not a tail call; the empty asm keeps GCC from making one (inferred: the real source probably had something after the call). */
#include "mem.h"

void mem_main_heap_free(void *pointer)
{
    mem_heap_free_checked(pointer);
    asm volatile("");
}

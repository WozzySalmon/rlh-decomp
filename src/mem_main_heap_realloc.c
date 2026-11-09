/* mem_main_heap_realloc 0x1bb320: byte for byte the original's (match_check.py: MATCH, 2026-11-09).
 * mem_heap_realloc on the main heap (verified). */
#include "mem.h"

void *mem_main_heap_realloc(void *pointer, int size)
{
    return mem_heap_realloc(mem_state.main_heap, pointer, size);
}

/* mem_main_heap_alloc 0x1bb2d0: byte for byte the original's (match_check.py: MATCH, 2026-11-09).
 * Allocates zeroed memory of `size` at `align` from the main heap (mem_state.main_heap, 0x364f90) (verified). */
#include "mem.h"

void *mem_main_heap_alloc(int size, int align)
{
    return mem_heap_alloc_zeroed(mem_state.main_heap, size, align);
}

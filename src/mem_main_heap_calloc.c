/* mem_main_heap_calloc 0x1bb350: mem_heap_calloc on the main heap (verified). */
#include "mem.h"

void *mem_main_heap_calloc(int count, int size)
{
    return mem_heap_calloc(mem_state.main_heap, count, size);
}

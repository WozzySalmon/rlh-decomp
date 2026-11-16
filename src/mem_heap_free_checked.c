/* mem_heap_free_checked 0x1bb118: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Frees a block only if its header points back at the payload; returns 0 when freed, else the pointer. */
#include "mem.h"

void *mem_heap_free_checked(void *pointer)
{
    MemBlock *block = (MemBlock *)((char *)pointer - 16);

    if (block->data == pointer) {
        mem_block_release(block);
        pointer = 0;
    }
    return pointer;
}

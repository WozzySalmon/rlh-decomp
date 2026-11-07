/* mem_block_claim 0x1baef0: marks a free heap block used for size bytes (plus the 16-byte header, rounded to 16), splitting off the rest as a new free block; returns the payload. */
#include "mem.h"

void *mem_block_claim(MemBlock *block, unsigned int size, MemBlock **out)
{
    MemBlock *rest;
    MemBlock *after;

    size = (size + 31) & ~15u;
    if (size < block->size) {
        rest = (MemBlock *)((char *)block + size);
        rest->data = 0;
        rest->prev = block;
        rest->size = block->size - size;
        after = block->next;
        rest->next = after;
        if (after)
            after->prev = rest;
        block->next = rest;
        block->size = size;
    }
    block->data = (char *)block + 16;
    if (out)
        *out = block;
    return block->data;
}

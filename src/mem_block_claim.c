/* mem_block_claim 0x1baef0: byte for byte the original's (match_check.py: MATCH, 2026-11-12, adopted).
 * Marks a free heap block used for size bytes (plus the 16-byte header, rounded to 16), splitting off the rest as
 * a new free block; returns the payload. MemBlock.data is an unsigned int, not a void * (include/mem.h), which
 * makes the compiler reload block->size after the two stores to the new block (it cannot prove a word store to the
 * block and the size field do not alias) as the original does, and keep the stores in the written order. */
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
    block->data = (unsigned int)block + 16;
    if (out)
        *out = block;
    return (void *)block->data;
}

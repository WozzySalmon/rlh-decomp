/* mem_block_release 0x1bb008: marks a heap block free and merges it with a free block after it and before it. */
#include "mem.h"

void mem_block_release(MemBlock *block)
{
    MemBlock *other = block->next;
    unsigned int total;
    MemBlock *after;

    block->data = 0;
    if (other && other->data == 0) {
        block->size += other->size;
        other = other->next;
        block->next = other;
        if (other)
            other->prev = block;
    }
    other = block->prev;
    if (other && other->data == 0) {
        total = other->size + block->size;
        after = block->next;
        other->next = after;
        other->size = total;
        if (after) {
            /* the original spins here if the heap is corrupt (verified: a loop on a
             * compare of other + total with after, no way out) */
            while ((char *)other + total != (char *)after)
                ;
            after->prev = other;
        }
    }
}

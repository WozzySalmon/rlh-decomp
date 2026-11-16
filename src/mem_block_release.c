/* mem_block_release 0x1bb008: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the merge's
 * spin re-reads other->size, the field it has just stored, instead of a local).
 * Marks a heap block free and merges it with a free block after it and before it. */
#include "mem.h"

void mem_block_release(MemBlock *block)
{
    MemBlock *other = block->next;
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
        after = block->next;
        other->next = after;
        other->size = other->size + block->size;
        if (after) {
            /* the original spins here if the heap is corrupt (verified: a loop on a
             * compare of other + other->size with after, no way out) */
            while ((char *)other + other->size != (char *)after)
                ;
            after->prev = other;
        }
    }
}

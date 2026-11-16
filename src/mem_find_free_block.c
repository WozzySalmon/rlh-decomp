/* mem_find_free_block 0x1baf58: byte for byte the original's (match_check.py: MATCH, 2026-11-12, the alignment
 * clamp as 'a = 64' with the test in a local of its own ('small = align < 65; if (small) a = align;'), so the test
 * is 'slti v0,align,65' on the parameter and 'movn' fills a from it, and the a+15 kept in its own local ('padded')
 * so the rounding adds a+15 to the size instead of folding (size+15)+a. The first block with room ends the search:
 * the padding split sits in 'if (misalign != 0)' and then the loop breaks, so every exit is the one return of
 * block).
 * First free block of a heap that holds size bytes at the alignment (capped at 64), splitting off the padding in
 * front; 0 if none. */
#include "mem.h"

MemBlock *mem_find_free_block(MemBlock *heap, unsigned int size, int align, int unused)
{
    int a = 64;
    MemBlock *block = heap;
    MemBlock *rest;
    MemBlock *after;
    unsigned int misalign;
    unsigned int pad;
    unsigned int base;
    unsigned int padded;
    int small;
    char *payload;

    small = align < 65;
    if (small)
        a = align;
    padded = a + 15;
    size = (size + padded) & -a;
    while (block) {
        if (block->data == 0 && block->size >= size) {
            base = (unsigned int)block + 16;
            misalign = base & (a - 1);
            if (misalign != 0) {
                payload = (char *)((base + a) & -a);
                after = block->next;
                pad = a - misalign;
                rest = (MemBlock *)(payload - 16);
                rest->data = 0;
                rest->next = after;
                rest->prev = block;
                rest->size = block->size - pad;
                if (rest->next)
                    rest->next->prev = rest;
                block->size = pad;
                block->next = rest;
                block = rest;
            }
            break;
        }
        block = block->next;
    }
    return block;
}

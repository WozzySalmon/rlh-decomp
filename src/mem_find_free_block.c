/* mem_find_free_block 0x1baf58: first free block of a heap that holds size bytes at the alignment (capped at 64), splitting off the padding in front; 0 if none. */
#include "mem.h"

MemBlock *mem_find_free_block(MemBlock *heap, unsigned int size, int align, int unused)
{
    int a = align < 65 ? align : 64;
    MemBlock *block = heap;
    MemBlock *rest;
    MemBlock *after;
    unsigned int misalign;
    unsigned int pad;
    char *payload;

    size = (size + (a + 15)) & -a;
    while (block) {
        if (block->data == 0 && block->size >= size) {
            misalign = ((unsigned int)block + 16) & (a - 1);
            if (misalign == 0)
                return block;
            payload = (char *)((((unsigned int)block + 16) + a) & -a);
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
            return rest;
        }
        block = block->next;
    }
    return 0;
}

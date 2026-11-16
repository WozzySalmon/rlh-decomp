/* mem_heap_realloc 0x1bb150: byte for byte the original's (match_check.py: MATCH, 2026-11-09 ).
 * It passes mem_find_free_block's unread fourth argument, 0, as the original does.
 * Resizes a block of a heap: a null pointer allocates (16-aligned, zeroed); a pointer that is not an in-use payload gives 0; otherwise the block is released (merging with free neighbours) and, if the merged block is too small, a free block is searched (16-aligned); with none, the renderer's allocator is asked, the new block zeroed and the old data copied (that path returns without clearing mem_in_alloc, as the original does); with one, the old data is copied into it. The block is claimed at `size` and the new tail zeroed (verified). */
#include "mem.h"
#include "system.h"

void *mem_heap_realloc(MemBlock *heap, void *pointer, unsigned int size)
{
    MemBlock *block;
    void *old;
    unsigned int old_size;
    char *result;

    mem_in_alloc = 1;
    if (pointer == 0)
        return mem_heap_alloc_zeroed(heap, size, 16);
    block = (MemBlock *)((char *)pointer - 16);
    old = block->data;
    result = 0;
    if (old == pointer) {
        old_size = block->size;
        mem_block_release(block);
        if (block->size < ((size + 31) & 0xfffffff0)) {
            block = mem_find_free_block(heap, size, 16, 0);
            if (block == 0) {
                result = render_alloc_hooks.alloc(size);
                if (result) {
                    memset(result, 0, size);
                    memcpy(result, old, old_size);
                }
                return result;
            }
            memcpy((char *)block + 16, old, old_size);
        }
        result = mem_block_claim(block, size, 0);
        if (old_size < size)
            memset(result + old_size, 0, size - old_size);
    }
    mem_in_alloc = 0;
    return result;
}

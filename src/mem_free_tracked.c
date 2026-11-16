/* mem_free_tracked 0x1bb888: byte for byte the original's (match_check.py: MATCH, 2026-11-12, a memory barrier
 * after each free stops GCC 2.9's sibling call (j) and gives the original's jal with one shared epilogue).
 * Removes a pointer from the tracking table and frees it from the main heap (layer 6) or its layer; untracked
 * pointers are left alone. */
#include "mem.h"

/* The original's two frees are jal with one shared epilogue after them (verified: the words), so each is followed
 * by a memory barrier: without it GCC 2.9 turns a call a void function ends with into a sibling call (j X). */
void mem_free_tracked(void *block)
{
    int layer;

    if (block) {
        layer = mem_tracking_remove((unsigned int)block);
        if (layer == 6) {
            mem_main_heap_free(block);
            __asm__ __volatile__("" ::: "memory");
        } else if (layer != 13) {
            mem_layer_free(block);
            __asm__ __volatile__("" ::: "memory");
        }
    }
}

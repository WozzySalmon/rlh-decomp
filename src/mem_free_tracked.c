/* mem_free_tracked 0x1bb888: byte for byte the original's (match_check.py: MATCH, 2026-11-20, in plain C: each
 * arm returns its free's result, which is why the original calls them (jal) and returns through one shared
 * epilogue where a call whose result is dropped becomes a tail call (j); it was a forced match before, with an
 * empty asm after each free).
 * Removes a pointer from the tracking table and frees it from the main heap (layer 6) or its layer, and returns
 * that free's result (inferred from the calls' form); untracked pointers are left alone, and then nothing is
 * returned (verified: v0 is not set on that path). Its callers were built seeing it return nothing (save.h, which
 * this file skips by MEM_FREE_TRACKED_DEFINITION). */
#define MEM_FREE_TRACKED_DEFINITION
#include "mem.h"

void *mem_free_tracked(void *block)
{
    int layer;

    if (block) {
        layer = mem_tracking_remove((unsigned int)block);
        if (layer == 6)
            return mem_main_heap_free(block);
        if (layer != 13)
            return mem_layer_free(block);
    }
}

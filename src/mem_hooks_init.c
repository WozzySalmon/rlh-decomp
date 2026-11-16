/* mem_hooks_init 0x1bbf28: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * makes layer 0 current and installs the four libc allocator functions as the renderer's allocator hooks (verified
 * from the words). */
#include "mem.h"
#include "system.h"

void mem_hooks_init(void)
{
    RenderAllocHooks hooks;

    hooks.alloc = malloc;
    hooks.resize = realloc;
    hooks.alloc_zeroed = calloc;
    hooks.release = free;
    mem_current_layer = 0;
    render_alloc_hooks = hooks;
}

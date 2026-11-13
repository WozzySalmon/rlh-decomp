/* menu_alloc 0x1ae3e0: byte for byte the original's (match_check.py: MATCH, 2026-11-12, written).
 * A menu allocation: it passes its argument straight to mem_alloc_tracked, the
 * tracked allocator of the current memory layer (verified from the words: one
 * call and nothing else; the role is inferred). The original keeps a real call
 * and frame, not a tail jump, and so does this: GCC 2.9 makes the sibling call
 * only when the call's value is unused (verified: a void wrapper becomes `j`). */
#include "mem.h"

void *menu_alloc(int size)
{
    return mem_alloc_tracked(size);
}

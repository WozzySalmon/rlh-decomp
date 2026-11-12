/* bolt_ptr_from_handle 0x185d48: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the
 * result starts as v0 and only the two last words clear it).
 * The bolt a handle names, or 0 when the slot is out of range or the generation is zero or stale.
 * The result is pinned to $2: without the pin the allocator keeps it in a2 and moves it to v0 at the return,
 * which the original doesn't do. */
#include "bolt.h"

Bolt *bolt_ptr_from_handle(int handle)
{
    int index = handle & 0xffff;
    unsigned int generation = (unsigned int)handle >> 16;
    register Bolt *bolt asm("$2") = 0;

    if (index >= 0 && index < bolt_pool.count && generation != 0) {
        bolt = bolt_pool.records + index;
        if (bolt->generation != generation)
            bolt = 0;
    }
    return bolt;
}

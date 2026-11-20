/* bolt_ptr_from_handle 0x185d48: byte for byte the original's (match_check.py: MATCH, 2026-11-20, in plain C: the
 * range tests in one if, the bolt returned from inside it and 0 at the end; it was a forced match before, the
 * result pinned to $2).
 * The bolt a handle names, or 0 when the slot is out of range or the generation is zero or stale. */
#include "bolt.h"

Bolt *bolt_ptr_from_handle(int handle)
{
    int index = handle & 0xffff;
    unsigned int generation = (unsigned int)handle >> 16;
    Bolt *bolt;

    if (index >= 0 && index < bolt_pool.count && generation != 0) {
        bolt = bolt_pool.records + index;
        if (bolt->generation == generation)
            return bolt;
    }
    return 0;
}

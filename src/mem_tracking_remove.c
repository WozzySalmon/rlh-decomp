/* mem_tracking_remove 0x1bb758: byte for byte the original's (match_check.py: MATCH, 2026-11-16, since the
 * tracking record's pointer is a pointer, stored after the size's load, not an unsigned int; mem.h).
 * Clears a pointer's tracking record and takes its size off the totals; returns its
 * layer, 13 if it was not tracked. */
#include "mem.h"

int mem_tracking_remove(unsigned int pointer)
{
    MemTrackRec *rec = mem_tracking_find(pointer, pointer);
    int layer;
    unsigned int size;

    if (rec == 0)
        return 13;
    layer = rec->layer;
    size = rec->size;
    rec->pointer = 0;
    mem_state.used[layer] -= size;
    mem_state.total_used -= size;
    mem_state.count -= 1;
    return layer;
}

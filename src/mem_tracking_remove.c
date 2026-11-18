/* mem_tracking_remove 0x1bb758: byte for byte the original's (match_check.py: MATCH, 2026-11-16, since the
 * tracking record's pointer field is stored through a void * view: read as the header's unsigned int it shares an
 * alias set with the mem_state loads, and the scheduler then put it in front of the size load).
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
    /* The field holds an allocation, so the original's store is a pointer store: with the field read as
     * `unsigned int` (as mem.h declares it) the store and the mem_state loads share an alias set, and the
     * scheduler then puts this store before the size load instead of after it (verified). */
    *(void **)&rec->pointer = 0;
    mem_state.used[layer] -= size;
    mem_state.total_used -= size;
    mem_state.count -= 1;
    return layer;
}

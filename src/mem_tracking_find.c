/* mem_tracking_find 0x1bb4e0: probes the 18000-slot hash table from the pointer's hash for the first record whose pointer field is key (0 finds an empty slot); 0 if none. */
#include "mem.h"

MemTrackRec *mem_tracking_find(unsigned int pointer, unsigned int key)
{
    unsigned int start;
    unsigned int i;
    MemTrackRec *rec;

    if (pointer == 0)
        return 0;
    start = ((pointer >> 16) << mem_hash_shift ^ (pointer & 0xffff)) % MEM_TRACK_SLOTS;
    i = start;
    rec = mem_state.table + start;
    do {
        if (rec->pointer == key)
            return rec;
        i++;
        rec++;
        if (!(i < MEM_TRACK_SLOTS)) {
            rec = mem_state.table;
            i = 0;
        }
    } while (i != start);
    return 0;
}

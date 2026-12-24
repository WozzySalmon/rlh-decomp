/* mem_tracking_find 0x1bb4e0: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since
 * mem_hash_shift is this file's own gp-relative word (OWN) and the body sits under if (pointer != 0), so the 0
 * return shares the epilogue).
 * Probes the 18000-slot hash table from the pointer's hash for the first record whose pointer field is key (0
 * finds an empty slot); 0 if none. */
#include "mem.h"

OWN(0x4104d0, int mem_hash_shift);   /* mem.h names it */

MemTrackRec *mem_tracking_find(unsigned int pointer, unsigned int key)
{
    unsigned int start;
    unsigned int i;
    MemTrackRec *rec;

    if (pointer != 0) {
        start = ((pointer >> 16) << mem_hash_shift ^ (pointer & 0xffff)) % MEM_TRACK_SLOTS;
        i = start;
        rec = mem_state.table + start;
        do {
            if ((unsigned int)rec->pointer == key)
                return rec;
            i++;
            rec++;
            if (!(i < MEM_TRACK_SLOTS)) {
                rec = mem_state.table;
                i = 0;
            }
        } while (i != start);
    }
    return 0;
}

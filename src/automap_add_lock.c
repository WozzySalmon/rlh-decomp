/* automap_add_lock 0x165398: byte for byte the original's (match_check.py: MATCH, 2026-11-15, since OWN
 * automap_loaded (gp-relative), the floor read through automap_floor_table.floor, and an empty asm after
 * mem_layer_pop for the one shared epilogue).
 * When the automap is loaded, adds a locked door's position to the floor's lock list unless one is there already.
 */
#include "automap.h"

OWN(0x40fbb0, int automap_loaded);

void automap_add_lock(RwV3d *position)
{
    RwV3d *lock;

    if (!automap_loaded)
        return;
    automap_floor_sync();
    if (list_find(automap_floor_table.floor->section->locks, position) != 0)
        return;
    mem_layer_push(3, 0);
    lock = mem_alloc_tracked(16);
    lock->x = position->x;
    lock->y = position->y;
    lock->z = position->z;
    list_add(automap_floor_table.floor->section->locks, 0, lock);
    mem_layer_pop(3);
    asm volatile("" ::: "memory");   /* nudge: the original calls it and returns through the one shared epilogue, not a tail call */
}

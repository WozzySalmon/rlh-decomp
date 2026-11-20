/* automap_add_lock 0x165398: byte for byte the original's (match_check.py: MATCH, 2026-11-20, in plain C: it
 * returns mem_layer_pop's result, which is why the original calls it (jal) and returns where a call whose result
 * is dropped becomes a tail call (j); it was a forced match before, with an empty asm after mem_layer_pop). OWN
 * automap_loaded (gp-relative), and the floor read through automap_floor_table.floor.
 * When the automap is loaded, adds a locked door's position to the floor's lock list unless one is there already,
 * and then returns mem_layer_pop's result (inferred from the call's form); on the early returns nothing is
 * returned (verified: v0 is not set there).
 */
#include "automap.h"

OWN(0x40fbb0, int automap_loaded);

unsigned int automap_add_lock(RwV3d *position)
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
    return mem_layer_pop(3);
}

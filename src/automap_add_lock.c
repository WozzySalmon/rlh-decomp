/* automap_add_lock 0x165398: when the automap is loaded, adds a locked door's position to the floor's lock list unless one is there already. */
#include "automap.h"

void automap_add_lock(RwV3d *position)
{
    RwV3d *lock;

    if (!automap_loaded)
        return;
    automap_floor_sync();
    if (list_find(automap_floor->section->locks, position) != 0)
        return;
    mem_layer_push(3, 0);
    lock = mem_alloc_tracked(16);
    lock->x = position->x;
    lock->y = position->y;
    lock->z = position->z;
    list_add(automap_floor->section->locks, 0, lock);
    mem_layer_pop(3);
}

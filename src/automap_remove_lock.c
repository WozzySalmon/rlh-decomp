/* automap_remove_lock 0x165560: when the automap is loaded, removes the lock at `position` from the floor's lock list if it is there. */
#include "automap.h"

void automap_remove_lock(RwV3d *position)
{
    AutomapNode *found, *prev;
    void *data;

    if (!automap_loaded)
        return;
    automap_floor_sync();
    found = list_find(automap_floor->section->locks, position);
    if (found == 0)
        return;
    mem_layer_push(3, 0);
    if (automap_floor->section->locks->head == found) {
        list_remove(automap_floor->section->locks, 0, &data);
    } else {
        prev = automap_floor->section->locks->head;
        while (prev->next != found)
            prev = prev->next;
        list_remove(automap_floor->section->locks, prev, &data);
    }
    mem_layer_pop(3);
}

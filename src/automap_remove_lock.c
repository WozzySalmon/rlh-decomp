/* automap_remove_lock 0x165560: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the floor
 * pointer is the floor table's own member (automap_floor_table.floor: one lui+addiu base for the whole function)
 * and automap_loaded is this file's gp-relative data (OWN)).
 * When the automap is loaded, removes the lock at `position` from the floor's lock list if it is there. */
#include "automap.h"

OWN(0x40fbb0, int automap_loaded);   /* automap.h names it */

void automap_remove_lock(RwV3d *position)
{
    AutomapNode *found, *prev;
    void *data;

    if (!automap_loaded)
        return;
    automap_floor_sync();
    found = list_find(automap_floor_table.floor->section->locks, position);
    if (found == 0)
        return;
    mem_layer_push(3, 0);
    if (automap_floor_table.floor->section->locks->head == found) {
        list_remove(automap_floor_table.floor->section->locks, 0, &data);
    } else {
        prev = automap_floor_table.floor->section->locks->head;
        while (prev->next != found)
            prev = prev->next;
        list_remove(automap_floor_table.floor->section->locks, prev, &data);
    }
    mem_layer_pop(3);
}

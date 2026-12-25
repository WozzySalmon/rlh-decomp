/* automap_find_room_by_id 0x165658: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * The room of the floor in view whose id matches, or 0. */
#include "automap.h"

AutomapRoom *automap_find_room_by_id(int id)
{
    AutomapFloor *floor = automap_floor_table.floor;
    int i;

    for (i = 0; i < floor->room_count; i++)
        if (floor->rooms[i].id == id)
            return &floor->rooms[i];
    return 0;
}

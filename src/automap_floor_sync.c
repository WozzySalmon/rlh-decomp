/* automap_floor_sync 0x167820: byte for byte the original's (match_check.py: MATCH, 2026-12-24, written plainly, a
 * step up or down through one inline helper).
 * Moves the floor in view one step toward the floor the player is on (verified). */
#include "automap.h"

static __inline__ void automap_show_floor(int floor)
{
    automap_floor_table.floor_index = floor;
    automap_floor_table.floor = &automap_floor_table.floors[floor];
}

void automap_floor_sync(void)
{
    int wanted = automap_floor_for_player();

    if (wanted == automap_floor_table.floor_index)
        return;
    if (automap_floor_table.floor_index < wanted)
        automap_show_floor(automap_floor_table.floor_index + 1);
    else if (wanted < automap_floor_table.floor_index)
        automap_show_floor(automap_floor_table.floor_index - 1);
}

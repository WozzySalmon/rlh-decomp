/* automap_floor_sync 0x167820: moves the floor in view one step toward the
 * floor the player is on (verified). */
#include "automap.h"

void automap_floor_sync(void)
{
    int wanted = automap_floor_for_player();
    int current = automap_floor_index;

    if (wanted == current)
        return;
    if (current < wanted)
        current++;
    else if (wanted < current)
        current--;
    automap_floor_index = current;
    automap_floor = &automap_floors[current];
}

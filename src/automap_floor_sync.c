/* automap_floor_sync 0x167820: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since a local byte
 * offset and an empty asm keep the multiply before the index store, as the original schedules them, and a table
 * pointer local gives the single lui/addiu base and the register allocation).
 * Moves the floor in view one step toward the
 * floor the player is on (verified). */
#include "automap.h"

void automap_floor_sync(void)
{
    int wanted = automap_floor_for_player();
    AutomapFloorTable *table;
    int offset;
    int current;

    table = &automap_floor_table;
    current = table->floor_index;
    if (wanted == current)
        return;
    if (current < wanted)
        current++;
    else if (wanted < current)
        current--;
    else
        return;
    /* the original multiplies the index before it stores it back (mult at +0x44, sw at +0x48):
     * the empty asm keeps that order, which the compiler's scheduler otherwise reverses */
    offset = current * (int)sizeof(AutomapFloor);
    asm volatile("");
    table->floor_index = current;
    table->floor = (AutomapFloor *)((char *)table->floors + offset);
}

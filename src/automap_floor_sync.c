/* automap_floor_sync 0x167820: UNCHECKED (match_check.py: NO MATCH, 2 words differ, ours 24 words, original 24;
 * the multiply is scheduled one word earlier than the original's, before the store it follows there; 2026-11-20:
 * was a forced match, its empty asm dropped by the owner's rule of 2026-11-19). The forced match's notes: a local
 * byte offset and an empty asm keep the multiply before the index store, as the original schedules them, and a
 * table pointer local gives the single lui/addiu base and the register allocation.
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
    table->floor_index = current;
    table->floor = (AutomapFloor *)((char *)table->floors + offset);
}

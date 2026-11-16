/* automap_explore 0x165c60: byte for byte the original's (match_check.py: MATCH, 2026-11-12, the record table read
 * through model_records and the automap globals through automap_floor_table, so the base 0x2e03c0 stays in s0
 * across the calls).
 * Each update, when the level has the automap's
 * model group (522): follows the player's floor, finds the room he is in,
 * and reveals the vertices around him (verified). */
#include "automap.h"
#include "anim.h"

#define AUTOMAP_GROUP 522   /* 0x20a (verified) */

void automap_explore(void)
{
    if (model_records[AUTOMAP_GROUP].clump == 0)
        return;
    automap_floor_table.room_id = 0;
    automap_floor_sync();
    if (automap_floor_table.floor->geometry == 0)
        return;
    automap_room_at_player();
    if (automap_floor_table.room_id != 0)
        automap_reveal();
}

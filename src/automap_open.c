/* automap_open 0x1675d0: byte for byte the original's (match_check.py: MATCH, 2026-11-12, the page's words reached
 * through automap_floor_table (one object), the floor record through model_records, the position copied into an
 * RwV3d member by member (the original's four frame stores), and the record pointer pinned to $2, which the C
 * alone would not give).
 * Opening the automap page: paints the explored
 * vertices, marks it opened and centres the pan on the player (verified).
 * The four float stores to the frame are the original's too: they are `p`,
 * written member by member (verified: two of them the same slot). */
#include "automap.h"
#include "anim.h"
#include "gameplay.h"
#include "actor.h"
#include "model.h"

#define AUTOMAP_GROUP 522   /* the floor models are groups 522 + floor (verified) */


void automap_open(void)
{
    Actor *player;
    RwV3d *pos;
    RwV3d p;
    int index;
    /* Pinned: the original builds the group record's address in v0 and loads
     * its clump into a0. Nothing in the C gives that pair (the allocator takes
     * the table base's register v1 for both), and the pin writes no
     * instruction; this block has no call between the value's set and use. */
    register ModelRecord *record asm("$2");

    if (automap_floor_table.floor == 0)
        return;
    index = AUTOMAP_GROUP + automap_floor_table.floor_index;
    record = &model_records[index];
    if (record->clump == 0)
        return;
    automap_paint();
    player = controlled_actor;
    pos = player->attach ? actor_target_position(player->attach) : &player->pos;
    p.x = pos->x;
    p.y = pos->y;
    p.z = pos->z;
    automap_floor_table.opened = 1;
    p.x = p.x - 256.0f;
    p.z = (0.0f - p.z) + 256.0f;
    automap_floor_table.pan_x = 0.0f - p.x;
    automap_floor_table.pan_y = 0.0f - p.z;
}

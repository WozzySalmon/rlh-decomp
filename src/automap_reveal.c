/* automap_reveal 0x165998: byte for byte the original's (match_check.py: MATCH, 2026-11-14, a local RwV3d centre
 * keeps the map position in the frame, the type letter is a signed char in a switch (the original's jump table),
 * and each case reads the part back through a pointer to its slot in the parts array).
 * Marks as explored the vertices of the player's
 * room's parts: for a part of type D/H (radius) the vertices within 6 units
 * of (x - 255, 255 - z); for type R the whole part (verified).
 * The type is a switch on the signed char name[4] - 'D' (verified: the
 * original's 47-entry jump table), and each case reads the part back through
 * its slot in the floor's parts array, as the original reloads it after the
 * name lookup (verified: the reload after the call). */
#include "automap.h"
#include "gameplay.h"
#include "renderware.h"
#include "model.h"
#include "actor.h"


static inline RwV3d *player_position(void)
{
    Actor *player = controlled_actor;

    return player->attach ? actor_target_position(player->attach) : &player->pos;
}

void automap_reveal(void)
{
    RwV3d *vertices = automap_floor_table.floor->vertices;
    RwV3d centre;
    AutomapRoom *room;
    int part;

    centre.x = player_position()->x;
    centre.y = 0.0f;
    centre.z = player_position()->z;
    centre.x -= 255.0f;
    centre.z = -(centre.z - 255.0f);
    model_name_get((void *)automap_floor_table.room_id);   /* result unused (verified) */
    room = automap_find_room_by_id(automap_floor_table.room_id);
    if (room == 0)
        return;
    for (part = room->first_part; part < room->end_part; part++) {
        AutomapPart **entry = automap_floor_table.floor->parts + part;
        char *name = model_name_get((*entry)->material);
        signed char kind = name[4] - 0x44;

        switch (kind) {
        case 0x0e: case 0x2e: {                      /* R r: the whole part */
            int i;

            for (i = 0; i < (*entry)->count; i++) {
                unsigned int v = (*entry)->indices[i];

                automap_floor_table.floor->explored[v >> 5] |= 1 << (v & 31);
            }
            break;
        }
        case 0x00: case 0x04: case 0x20: case 0x24: {  /* D H d h: within 6 */
            int i;

            for (i = 0; i < (*entry)->count; i++) {
                unsigned int v = (*entry)->indices[i];
                float dx = vertices[v].x - centre.x;
                float dy = vertices[v].y - centre.z;

                if (dx * dx + dy * dy < 36.0f)
                    automap_floor_table.floor->explored[v >> 5] |= 1 << (v & 31);
            }
            break;
        }
        }
    }
}

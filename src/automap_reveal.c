/* automap_reveal 0x165998: marks as explored the vertices of the player's
 * room's parts: for a part of type D/H (radius) the vertices within 6 units
 * of (x - 255, 255 - z); for type R the whole part (verified). */
#include "automap.h"
#include "gameplay.h"
#include "renderware.h"

char *model_name_get(void *object);                   /* 0x1d33c0 */
RwV3d *actor_target_position(void *target);           /* 0x1929b8 */

static RwV3d *player_position(void)
{
    Actor *player = controlled_actor;

    return player->attach ? actor_target_position(player->attach) : &player->pos;
}

void automap_reveal(void)
{
    RwV3d *vertices = automap_floor->vertices;
    float x, y;
    AutomapRoom *room;
    int part;

    x = player_position()->x - 255.0f;
    y = -(player_position()->z - 255.0f);
    model_name_get((void *)automap_room_id);   /* result unused (verified) */
    room = automap_find_room_by_id(automap_room_id);
    if (room == 0)
        return;
    for (part = room->first_part; part < room->end_part; part++) {
        AutomapPart *list = automap_floor->parts[part];
        char *name = model_name_get(automap_floor->parts[part]->material);
        int i;

        /* if-chains, not a switch: the checker links no jump tables */
        unsigned char kind = name[4] - 0x44;

        if (kind == 0x00 || kind == 0x04 || kind == 0x20 || kind == 0x24) {   /* D H d h */
            for (i = 0; i < list->count; i++) {
                int v = list->indices[i];
                float dx = vertices[v].x - x;
                float dy = vertices[v].y - y;

                if (dx * dx + dy * dy < 36.0f)
                    automap_floor->explored[v >> 5] |= 1 << (v & 31);
            }
        } else if (kind == 0x0e || kind == 0x2e) {                           /* R r */
            for (i = 0; i < list->count; i++) {
                int v = list->indices[i];

                automap_floor->explored[v >> 5] |= 1 << (v & 31);
            }
        }
    }
}

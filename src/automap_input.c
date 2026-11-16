/* automap_input 0x1676a0: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the pad word is
 * read as pad_ports[0].buttons (the big array's address built in v0, its +0x100 folded into the load), and the
 * player position is copied into a local RwV3d member by member before the pan is computed).
 * The automap page's input: each held D-pad bit
 * moves the pan by 0.005 / scale; Circle (0x20) centres it on the player
 * as automap_open does (verified). */
#include "automap.h"
#include "input.h"
#include "gameplay.h"

void automap_input(void)
{
    RwV3d here, *pos;
    int held;

    held = pad_ports[0].buttons;
    if (held & 0x4000)
        automap_floor_table.pan_y = automap_floor_table.pan_y - 1.0f / automap_floor_table.scale * 0.005f;
    if (held & 0x1000)
        automap_floor_table.pan_y = automap_floor_table.pan_y + 1.0f / automap_floor_table.scale * 0.005f;
    if (held & 0x8000)
        automap_floor_table.pan_x = automap_floor_table.pan_x - 1.0f / automap_floor_table.scale * 0.005f;
    if (held & 0x2000)
        automap_floor_table.pan_x = automap_floor_table.pan_x + 1.0f / automap_floor_table.scale * 0.005f;
    if (held & 0x20) {
        Actor *player = controlled_actor;

        pos = &player->pos;
        if (player->attach)
            pos = actor_target_position(player->attach);
        here.x = pos->x;
        here.y = pos->y;
        here.z = pos->z;
        here.x = here.x - 256.0f;
        here.z = (0.0f - here.z) + 256.0f;
        automap_floor_table.pan_x = 0.0f - here.x;
        automap_floor_table.pan_y = 0.0f - here.z;
    }
}

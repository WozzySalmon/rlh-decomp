/* automap_input 0x1676a0: the automap page's input: each held D-pad bit
 * moves the pan by 0.005 / scale; Circle (0x20) centres it on the player
 * as automap_open does (verified). */
#include "automap.h"
#include "gameplay.h"
#include "camera_actor.h"

RwV3d *actor_target_position(void *target);           /* 0x1929b8 */

void automap_input(void)
{
    unsigned int held = pad_buttons;

    if (held & 0x4000)
        automap_pan_y = automap_pan_y - 1.0f / automap_scale * 0.005f;
    if (held & 0x1000)
        automap_pan_y = automap_pan_y + 1.0f / automap_scale * 0.005f;
    if (held & 0x8000)
        automap_pan_x = automap_pan_x - 1.0f / automap_scale * 0.005f;
    if (held & 0x2000)
        automap_pan_x = automap_pan_x + 1.0f / automap_scale * 0.005f;
    if (held & 0x20) {
        Actor *player = controlled_actor;
        RwV3d *pos = player->attach ? actor_target_position(player->attach) : &player->pos;
        float x = pos->x - 256.0f;
        float z = (0.0f - pos->z) + 256.0f;

        automap_pan_x = 0.0f - x;
        automap_pan_y = 0.0f - z;
    }
}

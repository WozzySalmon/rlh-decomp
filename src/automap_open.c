/* automap_open 0x1675d0: opening the automap page: paints the explored
 * vertices, marks it opened and centres the pan on the player (verified). */
#include "automap.h"
#include "anim.h"
#include "gameplay.h"

#define AUTOMAP_GROUP 522   /* the floor models are groups 522 + floor (verified) */

RwV3d *actor_target_position(void *target);           /* 0x1929b8 */

void automap_open(void)
{
    Actor *player;
    RwV3d *pos;
    float x, z;

    if (automap_floor == 0)
        return;
    if (model_groups[AUTOMAP_GROUP + automap_floor_index].clump == 0)
        return;
    automap_paint();
    player = controlled_actor;
    pos = player->attach ? actor_target_position(player->attach) : &player->pos;
    automap_opened = 1;
    x = pos->x - 256.0f;
    z = (0.0f - pos->z) + 256.0f;
    automap_pan_x = 0.0f - x;
    automap_pan_y = 0.0f - z;
}

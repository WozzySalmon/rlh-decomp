/* platform_panel_position 0x1cd1b8: The world position of a platform's control panel (the model frame of id 10) into
 * *out, returning 1; or its own position and 0 when it has no such frame.
 * Written this way to match: the two arms are an if/else and the copy is three float assignments, which gives the beql
 * and the a0 base with the float copies. */
#include "platform.h"

int platform_panel_position(Actor *platform, RwV3d *out)
{
    void *frame = anim_find_frame_by_id(platform->anim, 10);
    RwV3d *pos;

    if (frame) {
        frame_world_position(frame, out);
        return 1;
    }
    if (platform->attach)
        pos = actor_target_position(platform->attach);
    else
        pos = &platform->pos;
    out->x = pos->x;
    out->y = pos->y;
    out->z = pos->z;
    return 0;
}

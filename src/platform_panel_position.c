/* platform_panel_position 0x1cd1b8: the world position of a platform's control panel (the model frame of id 10) into *out, returning 1; or its own position and 0 when it has no such frame. */
#include "platform.h"

int platform_panel_position(Actor *platform, RwV3d *out)
{
    void *frame = anim_find_frame_by_id(platform->anim, 10);
    RwV3d *pos;

    if (frame) {
        frame_world_position(frame, out);
        return 1;
    }
    pos = platform->attach ? actor_target_position(platform->attach) : &platform->pos;
    *out = *pos;
    return 0;
}

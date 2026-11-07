/* cinematic_ready 0x1d0968: 1 only in cinematic mode 1 with the letterbox fully in, no fade, no chase-camera frame and no struggle running. */
#include "screenfx.h"

int cinematic_ready(void)
{
    int r = 0;

    if (cinematic_mode == 1 && letterbox_amount == 0.5f && fade_time_left == 0.0f
        && fade_out == 0 && stick_frame_side == 0) {
        r = cinematic_mode;
        if (struggle_manager)
            r = 0;
    }
    return r;
}

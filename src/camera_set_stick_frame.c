/* camera_set_stick_frame 0x194c60: stores the stick direction in frame 1
 * while a refocus is under way without a hold, else in frame 0. */
#include "chase.h"

void camera_set_stick_frame(RwV3d *direction)
{
    StickFrame *frame = &stick_frames[0];

    if (camera_refocus && !camera_hold_pending)
        frame = &stick_frames[1];
    frame->direction = *direction;
}

/* camera_set_stick_frame 0x194c60: Stores the stick direction in frame 1 while a refocus is under way without a hold,
 * else in frame 0 (verified).
 * Written this way to match: the direction is copied whole by an inline helper in both arms of the frame test (GCC
 * merges the y and z tails, and x lands in $f1). */
#include "chase.h"

void camera_set_stick_frame(RwV3d *direction)
{
    if (camera_refocus && !camera_hold_pending)
        copy_vec3(&stick_frame_next.direction, direction);
    else
        copy_vec3(&stick_frame.direction, direction);
}

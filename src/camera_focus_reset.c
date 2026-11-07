/* camera_focus_reset 0x194cb0: raises the camera's refocus flag, records
 * whether to hold (a zero argument clears frame 1 and the hold), and
 * copies the pad's stick values. */
#include "path.h"
#include "chase.h"

void camera_focus_reset(int hold_pending)
{
    camera_refocus = 1;
    if (hold_pending) {
        camera_hold_pending = 1;
    } else {
        camera_hold_pending = 0;
        stick_frames[1].direction.x = 0.0f;
        stick_frames[1].direction.y = 0.0f;
        stick_frames[1].direction.z = 0.0f;
    }
    stick_copy[1] = (float)pad_stick_y;
    stick_copy[0] = (float)pad_stick_x;
}

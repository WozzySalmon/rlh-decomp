/* camera_focus_reset 0x194cb0: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the clear
 * goes through one pointer to frame 1's direction (three stores off one base) and the stick words are read from
 * pad_ports' address as offsets).
 * Raises the camera's refocus flag, records whether to hold (a zero
 * argument clears frame 1 and the hold), and copies the pad's stick
 * values, pad_ports[0].analog[2] and [3] (verified from the words: the
 * original builds pad_ports' address and loads both off it). */
#include "path.h"
#include "chase.h"
#include "input.h"

void camera_focus_reset(int hold_pending)
{
    RwV3d *dir;

    camera_refocus = 1;
    if (hold_pending) {
        camera_hold_pending = 1;
    } else {
        camera_hold_pending = 0;
        dir = &stick_frame_next.direction;
        dir->x = dir->y = dir->z = 0.0f;
    }
    stick_copy[0] = (float)pad_ports[0].analog[2];
    stick_copy[1] = (float)pad_ports[0].analog[3];
}

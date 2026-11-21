/* camera_set_stick_frame 0x194c60: UNCHECKED (match_check.py: NO MATCH, 4 words differ, ours 19 words, original
 * 19; the copied x is in f0 where the original has f1; 2026-11-20: was a forced match, its register pin
 * dropped by the owner's rule of 2026-11-19; 2026-11-21: an x local, a start value for it and x reused for z
 * don't move it).
 * Stores the stick direction in frame 1 while a refocus is under way without a hold, else in frame 0. The frame
 * is chosen in an if/else whose arms each store the direction's x, and the shared tail stores y and z, the order
 * the original lays them out in (verified from the words). */
#include "chase.h"

void camera_set_stick_frame(RwV3d *direction)
{
    StickFrame *frame;

    if (camera_refocus && !camera_hold_pending) {
        frame = &stick_frames[1];
        frame->direction.x = direction->x;
    } else {
        frame = &stick_frames[0];
        frame->direction.x = direction->x;
    }
    frame->direction.y = direction->y;
    frame->direction.z = direction->z;
}

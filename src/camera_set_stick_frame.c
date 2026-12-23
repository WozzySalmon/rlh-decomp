/* camera_set_stick_frame 0x194c60: byte for byte the original's (match_check.py: MATCH, 2026-12-23, since the
 * direction is copied whole by an inline helper in both arms of the frame test (GCC merges the y and z tails, and x
 * lands in $f1)).
 * Stores the stick direction in frame 1 while a refocus is under way without a hold, else in frame 0 (verified). */
#include "chase.h"

static __inline__ void copy_vec3(RwV3d *dst, RwV3d *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

void camera_set_stick_frame(RwV3d *direction)
{
    if (camera_refocus && !camera_hold_pending)
        copy_vec3(&stick_frames[1].direction, direction);
    else
        copy_vec3(&stick_frames[0].direction, direction);
}

/* camera_position 0x1a05a8: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since the change
 * decomp-permuter found (2026-11-13; research/permuter/tries/camera_position.c)).
 * Copies the camera's target word block (+0x10, the point looked at) and returns out. */
#include "camera.h"

RwV3d *camera_position(RwV3d *out, Camera *camera)
{
    RwV3d *target;

    target = &camera->target;   /* nudge: through a pointer, as the original reads it */
    out->x = target->x;
    out->y = target->y;
    out->z = target->z;
    return out;
}

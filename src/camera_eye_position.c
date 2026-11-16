/* camera_eye_position 0x1a0588: byte for byte the original's (match_check.py: MATCH, 2026-11-15, since it returns
 * out, which needs sound.h's declaration to return RwV3d *).
 * Copies the camera's eye and returns out. */
#include "sound.h"
#include "camera.h"

RwV3d *camera_eye_position(RwV3d *out, void *camera_in)
{
    Camera *camera = camera_in;

    out->x = camera->eye.x;
    out->y = camera->eye.y;
    out->z = camera->eye.z;
    return out;
}

/* camera_eye_position 0x1a0588: Copies the camera's eye and returns out.
 * Written this way to match: it returns out, which needs sound.h's declaration to return RwV3d *. */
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

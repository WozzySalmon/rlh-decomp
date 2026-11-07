/* camera_position 0x1a05a8: copies the camera's target word block (+0x10, the point looked at) and returns out. */
#include "camera.h"

RwV3d *camera_position(RwV3d *out, Camera *camera)
{
    out->x = camera->target.x;
    out->y = camera->target.y;
    out->z = camera->target.z;
    return out;
}

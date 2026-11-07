/* camera_place_at_point 0x1a03a0: camera_place_at with a point's coordinates. */
#include "camera.h"

int camera_place_at_point(Camera *camera, RwV3d *point)
{
    return camera_place_at(camera, point->x, point->y, point->z);
}

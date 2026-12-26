/* camera_fov 0x1a0708: The view angle camera_set_view_window stored. */
#include "camera.h"

float camera_fov(Camera *camera)
{
    return camera->fov;
}

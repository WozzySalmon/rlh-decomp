/* camera_forward_vector 0x1a05d0: the view's third column negated (the way the camera looks); returns out. */
#include "camera.h"

RwV3d *camera_forward_vector(RwV3d *out, Camera *camera)
{
    out->x = -camera->view[0][2];
    out->y = -camera->view[1][2];
    out->z = -camera->view[2][2];
    return out;
}

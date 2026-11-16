/* camera_forward_vector 0x1a05d0: byte for byte the original's (match_check.py: MATCH, 2026-11-15, since the
 * result is built in a stack RwV3d, then copied to out field by field (the original's dead stack copy, a 16-byte
 * frame)).
 * The view's third column negated (the way the camera looks); returns out. */
#include "camera.h"

RwV3d *camera_forward_vector(RwV3d *out, Camera *camera)
{
    RwV3d v;
    v.x = -camera->view[0][2];
    v.y = -camera->view[1][2];
    v.z = -camera->view[2][2];
    out->x = v.x;
    out->y = v.y;
    out->z = v.z;
    return out;
}

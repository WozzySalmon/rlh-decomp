/* camera_look_at 0x1a0280: byte for byte the original's (match_check.py: MATCH, 2026-12-23, since the target is
 * copied by an inline helper).
 * Points the camera at `target` (up = +y): the view rows take the look-at matrix's right and at axes negated and its
 * up axis, transposed; then the eye offset is rebuilt. */
#include "camera.h"

static __inline__ void copy_vec3(RwV3d *dst, RwV3d *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static __inline__ void set_vec3(RwV3d *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

void camera_look_at(Camera *camera, RwV3d *target)
{
    RwMatrix m;
    RwV3d up, *u = &up;
    float one;

    copy_vec3(&camera->target, target);
    up.x = 0.0f;
    one = 1.0f;
    u->y = one;
    up.z = 0.0f;
    matrix_look_at(&m, &camera->eye, target, u);
    camera->view[0][0] = -m.right.x;
    camera->view[1][0] = -m.right.y;
    camera->view[2][0] = -m.right.z;
    camera->view[0][1] = m.up.x;
    camera->view[1][1] = m.up.y;
    camera->view[2][1] = m.up.z;
    camera->view[0][2] = -m.at.x;
    camera->view[1][2] = -m.at.y;
    camera->view[2][2] = -m.at.z;
    camera_update_eye_offset(camera);
}

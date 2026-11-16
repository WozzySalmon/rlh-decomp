/* camera_set_view_rows 0x1a0208: byte for byte the original's (match_check.py: MATCH, 2026-11-15, since the x
 * multiply comes after the nine row copies and y, z go through a pointer to the target (a local RwV3d *)).
 * Copies the matrix's rows into the view's rows as columns (transposed, the 3x3 part), and zeroes the target (by
 * multiplying it by 0.0). */
#include "camera.h"

void camera_set_view_rows(Camera *camera, RwMatrix *m)
{
    float zero = 0.0f;
    RwV3d *target = &camera->target;

    camera->view[0][0] = m->right.x;
    camera->view[0][1] = m->up.x;
    camera->view[0][2] = m->at.x;
    camera->view[1][0] = m->right.y;
    camera->view[1][1] = m->up.y;
    camera->view[1][2] = m->at.y;
    camera->view[2][0] = m->right.z;
    camera->view[2][1] = m->up.z;
    camera->view[2][2] = m->at.z;
    camera->target.x *= zero;
    target->y *= zero;
    target->z *= zero;
}

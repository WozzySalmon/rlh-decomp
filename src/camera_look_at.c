/* camera_look_at 0x1a0280: byte for byte the original's (match_check.py: MATCH, 2026-11-17, volatile views of the target and up vectors keep the store order, with a plain store to up.z so reorg fills the call delay slot, plus a $f2 pin for the 1.0f constant).
 * Points the camera at `target` (up = +y): the
 * view rows take the look-at matrix's right and at axes negated and its
 * up axis, transposed; then the eye offset is rebuilt. */
#include "camera.h"

void camera_look_at(Camera *camera, RwV3d *target)
{
    RwMatrix m;
    /* nudge: volatile keeps the target and up stores in the original order */
    volatile RwV3d up, *tp, *u = &up;
    register float one asm("$f2");

    tp = &camera->target;
    camera->target.x = target->x;
    tp->y = target->y;
    tp->z = target->z;
    up.x = 0.0f;
    /* nudge: the original keeps the 1.0f constant in $f2 */
    one = 1.0f;
    u->y = one;
    /* nudge: a plain store here lets reorg put it in the call delay slot */
    *(float *)&up.z = 0.0f;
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

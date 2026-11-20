/* camera_look_at 0x1a0280: UNCHECKED (match_check.py: NO MATCH, 11 words differ, ours 53 words, original 53; two
 * stack vector pointers swap v1 and t0, a float constant is in f1 where the original has f2, and the up vector's
 * stores are scheduled in another order; 2026-11-20: was a forced match, its volatile local dropped by the owner's
 * rule of 2026-11-19). The forced match's notes: volatile views of the target and up vectors keep the store order,
 * with a plain store to up.z so reorg fills the call delay slot.
 * Points the camera at `target` (up = +y): the
 * view rows take the look-at matrix's right and at axes negated and its
 * up axis, transposed; then the eye offset is rebuilt. */
#include "camera.h"

void camera_look_at(Camera *camera, RwV3d *target)
{
    RwMatrix m;
    RwV3d up, *tp, *u = &up;
    float one;

    tp = &camera->target;
    camera->target.x = target->x;
    tp->y = target->y;
    tp->z = target->z;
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

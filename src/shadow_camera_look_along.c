/* shadow_camera_look_along 0x153518: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since the
 * VU0 unit vector's buffer is the up vector itself (16-byte aligned, reached through a pointer, up.y stored
 * through it), the frame's modelling matrix is a separate local, and look_at is copied through a stack temporary).
 * Aims the shadow camera's frame along the unit vector from `from` to `to` (a look-along matrix with y up) and
 * records the matrix's at axis in shadow_state.look_at. */
#include "shadow.h"
#include "camera_actor.h"
#include "light.h"

void shadow_camera_look_along(RwV3d *from, RwV3d *to)
{
    RwV3d direction;
    RwV3d up __attribute__((aligned(16)));   /* also the VU0 unit vector's buffer, as in the original (verified: the same stack slot) */
    RwMatrix m;
    RwV3d tmp;
    RwFrame *frame = shadow_state.camera->frame;
    RwMatrix *fm = &frame->modelling;
    float *p = (float *)&up;

    direction.x = to->x - from->x;
    direction.y = to->y - from->y;
    direction.z = to->z - from->z;
    p[0] = direction.x; p[1] = direction.y; p[2] = direction.z;
    __asm__ __volatile__(
        "lqc2 $vf5, 0(%1)\n\t"
        "vmul.xyz $vf4, $vf5, $vf5\n\t"
        "vaddy.x $vf4, $vf4, $vf4\n\t"
        "vaddz.x $vf4, $vf4, $vf4\n\t"
        "vrsqrt Q, $vf0w, $vf4x\n\t"
        "vwaitq\n\t"
        "vmulq.xyz $vf5, $vf5, Q\n\t"
        "vnop\n\t"
        "sqc2 $vf5, 0(%1)\n\t"
        : "=m"(up) : "r"(p), "0"(up));
    direction.x = p[0]; direction.y = p[1]; direction.z = p[2];
    matrix_identity(&m);
    up.x = 0.0f;
    p[1] = 1.0f;       /* through the buffer pointer: the original stores up.y off the register, x and z off sp */
    up.z = 0.0f;
    actor_matrix_look_along(&m, &direction, &up);
    frame_set_matrix(&m, fm);
    shadow_state.look_at = tmp = m.at;
    RwFrameUpdateObjects(frame);
}

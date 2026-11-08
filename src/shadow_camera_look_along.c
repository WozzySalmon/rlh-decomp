/* shadow_camera_look_along 0x153518: aims the shadow camera's frame along the unit vector from `from` to `to` (a look-along matrix with y up) and records the matrix's at axis in shadow_state.look_at. */
#include "shadow.h"
#include "camera_actor.h"
#include "light.h"

/* unit vector on VU0 (vrsqrt), as the original does inline (verified) */
static void unit_vector(RwV3d *v)
{
    float t[4] __attribute__((aligned(16)));

    t[0] = v->x; t[1] = v->y; t[2] = v->z; t[3] = 0.0f;
    __asm__ __volatile__(
        "lqc2 $vf5, %0\n\t"
        "vmul.xyz $vf4, $vf5, $vf5\n\t"
        "vaddy.x $vf4, $vf4, $vf4\n\t"
        "vaddz.x $vf4, $vf4, $vf4\n\t"
        "vrsqrt Q, $vf0w, $vf4x\n\t"
        "vwaitq\n\t"
        "vmulq.xyz $vf5, $vf5, Q\n\t"
        "vnop\n\t"
        "sqc2 $vf5, %0\n\t"
        : "+m"(t));
    v->x = t[0]; v->y = t[1]; v->z = t[2];
}

void shadow_camera_look_along(RwV3d *from, RwV3d *to)
{
    RwV3d direction;
    RwV3d up;
    RwMatrix m;
    RwFrame *frame = shadow_state.camera->frame;

    direction.x = to->x - from->x;
    direction.y = to->y - from->y;
    direction.z = to->z - from->z;
    unit_vector(&direction);
    matrix_identity(&m);
    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;
    actor_matrix_look_along(&m, &direction, &up);
    frame_set_matrix(&m, &frame->modelling);
    shadow_state.look_at = m.at;
    RwFrameUpdateObjects(frame);
}

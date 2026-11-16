/* shadow_camera_set_origin 0x153660: places the shadow camera's frame at `point`, then moves it back along its at
 * axis by half the camera's far plane. */
#include "shadow.h"

void shadow_camera_set_origin(RwV3d *point)
{
    RwFrame *frame = shadow_state.camera->frame;
    RwMatrix *m = &frame->modelling;

    m->pos = *point;
    m->pos.x += m->at.x * (shadow_state.camera->far_plane * -0.5f);
    m->pos.y += m->at.y * (shadow_state.camera->far_plane * -0.5f);
    m->pos.z += m->at.z * (shadow_state.camera->far_plane * -0.5f);
    RwMatrixUpdate(m);
    RwFrameUpdateObjects(frame);
}

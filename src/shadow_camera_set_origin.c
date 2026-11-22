/* shadow_camera_set_origin 0x153660: byte for byte the original's (match_check.py: MATCH, 2026-11-21).
 * Places the shadow camera's frame at `point`, then moves it back along its at
 * axis by half the camera's far plane. */
#include "shadow.h"

void shadow_camera_set_origin(RwV3d *point)
{
    RwFrame *frame = shadow_state.camera->frame;
    RwV3d tmp;
    RwMatrix *m;
    RwV3d *pos;

    tmp = *point;
    frame->modelling.pos = tmp;
    /* RenderWare's RwV3dAssign / RwV3dIncrementScaled MACRO_START/MACRO_STOP;
     * nudge: the do-while(0) blocks keep -0.5f after the position copy and
     * give m, pos and camera the original's a0, a1 and v0. */
    do { } while (0);
    m = &frame->modelling;
    pos = &frame->modelling.pos;
    do {
        pos->x += m->at.x * (shadow_state.camera->far_plane * -0.5f);
        pos->y += m->at.y * (shadow_state.camera->far_plane * -0.5f);
        pos->z += m->at.z * (shadow_state.camera->far_plane * -0.5f);
    } while (0);
    RwMatrixUpdate(m);
    RwFrameUpdateObjects(frame);
}

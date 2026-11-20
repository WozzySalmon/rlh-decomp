/* shadow_camera_set_origin 0x153660: UNCHECKED (match_check.py: NO MATCH, 48 words differ, ours 53 words, original
 * 52; without the pins and the opaque frame copy the matrix and position bases take other registers (v0 and a2 for
 * the original's a0 and a1) and the -0.5 constant is made at the start (one word longer); 2026-11-20: was a forced
 * match, its four register pins and three empty asms dropped by the owner's rule of 2026-11-19). The forced
 * match's notes: the frame/pointer copy nudges put addiu a0,s0,16 and addiu a1,s0,64 in the original order with
 * the camera reload after both.
 * Places the shadow camera's frame at `point`, then moves it back along its at
 * axis by half the camera's far plane. */
#include "shadow.h"

void shadow_camera_set_origin(RwV3d *point)
{
    RwFrame *frame = shadow_state.camera->frame;
    RwV3d tmp;
    frame->modelling.pos = tmp = *point;
       /* barrier: keeps the copy and the -0.5f load in the original's positions */
    {
        RwMatrix *m = &frame->modelling;
        RwFrame *frame2;
        RwV3d *pos;
        frame2 = frame;
        pos = &frame2->modelling.pos;
        pos->x += m->at.x * (shadow_state.camera->far_plane * -0.5f);
        pos->y += m->at.y * (shadow_state.camera->far_plane * -0.5f);
        pos->z += m->at.z * (shadow_state.camera->far_plane * -0.5f);
        RwMatrixUpdate(m);
    }
    RwFrameUpdateObjects(frame);
}

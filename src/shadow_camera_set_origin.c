/* shadow_camera_set_origin 0x153660: byte for byte the original's (match_check.py: MATCH, 2026-11-17, since the
 * frame/pointer copy nudges put addiu a0,s0,16 and addiu a1,s0,64 in the original order with the camera reload
 * after both).
 * Places the shadow camera's frame at `point`, then moves it back along its at
 * axis by half the camera's far plane. */
#include "shadow.h"

void shadow_camera_set_origin(RwV3d *point)
{
    register RwFrame *frame asm("$16") = shadow_state.camera->frame;   /* nudge: the original keeps the frame in s0 */
    RwV3d tmp;
    frame->modelling.pos = tmp = *point;
    asm volatile("" ::: "memory");   /* barrier: keeps the copy and the -0.5f load in the original's positions */
    {
        register RwMatrix *m asm("$4") = &frame->modelling;   /* nudge: the matrix base is a0 for the at loads and the update call */
        register RwFrame *frame2 asm("$16");   /* nudge: the position base comes from the s0 frame copy */
        register RwV3d *pos asm("$5");         /* nudge: the original keeps the position base in a1 */
        asm volatile("" : "=r"(frame2) : "0"(frame));   /* nudge: opaque frame copy for the position base, no instruction */
        pos = &frame2->modelling.pos;
        asm volatile("" : : "r"(m), "r"(pos));   /* nudge: both bases before the camera reload */
        pos->x += m->at.x * (shadow_state.camera->far_plane * -0.5f);
        pos->y += m->at.y * (shadow_state.camera->far_plane * -0.5f);
        pos->z += m->at.z * (shadow_state.camera->far_plane * -0.5f);
        RwMatrixUpdate(m);
    }
    RwFrameUpdateObjects(frame);
}

/* beam_draw_all 0x1c6b88: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since gs_reg_set is
 * called as returning int (decomp-permuter, 2026-11-13)).
 * Draws every live beam. Unless a menu is up (the
 * sub-mode is not 0 or -1; verified from the words) it first updates the
 * beams, then saves render state 20, sets the render states the beam draw
 * works in, and for each of the 32 slots whose life is above zero draws the
 * 12-vertex wide strip (only when the beam is wide, with the particle
 * texture) and the 6-vertex narrow strip (the beam texture), each through
 * the immediate-mode transform: when the transform accepts the strip it is
 * rendered and the batch ended. Finally it puts state 20, state 8 and the GS
 * register back. */
#include "fx.h"
#include "screen.h"
#include "renderware.h"
#include "hud.h"

/* The beam's two vertex strips are the pad at Beam +0x8c: 12 immediate-mode
 * vertices at +0x8c, then 6 at +0x23c (verified: the counts here and the
 * vertex writes beam_update_all makes through the same offsets). Each
 * strip moves by the record's 800 bytes from slot to slot. */
#define BEAM_WIDE_VERTICES   140
#define BEAM_NARROW_VERTICES 572

void beam_draw_all(void)
{
    int saved;                  /* render state 20 before the beams changed it */
    Beam *beam;
    int i;
    int offset;
    int textured;
    Im3DVertex *strip;

    if ((unsigned int)(game_sub_mode + 1) < 2)
        beam_update_all();
    RwRenderStateGet(rwRENDERSTATECULLMODE, &saved);
    RwRenderStateSet(rwRENDERSTATECULLMODE, rwCULLMODECULLNONE);
    RwRenderStateSet(rwRENDERSTATESHADEMODE, rwSHADEMODEGOURAUD);
    RwRenderStateSet(rwRENDERSTATEZTESTENABLE, 1);
    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, 0);
    RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, 1);
    RwRenderStateSet(rwRENDERSTATESRCBLEND, rwBLENDSRCALPHA);
    RwRenderStateSet(rwRENDERSTATEDESTBLEND, rwBLENDINVSRCALPHA);
    RwRenderStateSet(rwRENDERSTATETEXTUREFILTER, rwFILTERLINEAR);
    RwRenderStateSet(rwRENDERSTATETEXTUREADDRESS, rwTEXTUREADDRESSWRAP);
    ((int (*)(int, int))gs_reg_set)(1, 0);   /* nudge: gs_reg_set returns an int; hud.h still says void, and changing it there changes three files that don't match yet */
    for (i = 0; i < 32; i++) {
        beam = &beams[i];
        offset = i * 800;
        if (beam->life <= 0)
            continue;
        textured = beam->texture_raster != 0;
        if (beam->wide) {
            RwRenderStateSet(rwRENDERSTATETEXTURERASTER, (int)beam->particle_raster);
            strip = (Im3DVertex *)((char *)beams + BEAM_WIDE_VERTICES + offset);
            if (rw_im3d_transform(strip, 12, 0, textured)) {
                RwIm3DRenderPrimitive(3);
                RwIm3DEnd();
            }
        }
        RwRenderStateSet(rwRENDERSTATETEXTURERASTER, (int)beam->texture_raster);
        strip = (Im3DVertex *)((char *)beams + BEAM_NARROW_VERTICES + offset);
        if (rw_im3d_transform(strip, 6, 0, textured)) {
            RwIm3DRenderPrimitive(3);
            RwIm3DEnd();
        }
    }
    ((int (*)(int, int))gs_reg_set)(1, 1);
    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, 1);
    RwRenderStateSet(rwRENDERSTATECULLMODE, saved);
}

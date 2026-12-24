/* decal_blend_state_set 0x1df250: byte for byte the original's (match_check.py: MATCH, 2026-12-24, since it is
 * written plainly: a for loop over the slots by index, with one count += 6).
 * Sets the render states for decals, steps the decal pool (decal_update), then draws the live decals: it walks the
 * 256 slots, groups consecutive slots that share a texture, and draws each group's six-vertex quads as one run of
 * triangles (verified from the words; the render state numbers' meanings are open). A slot with alpha 0 ends the
 * group's texture. The last states are reset (GS setting 1 to 1, render state 8 to 1) on the way out. */
#include "decal.h"
#include "renderware.h"
#include "hud.h"

void decal_blend_state_set(void)
{
    void *texture = 0;
    int count = 0;
    DecalVertex *run = 0;
    int i;

    RwRenderStateSet(rwRENDERSTATESHADEMODE, rwSHADEMODEGOURAUD);
    RwRenderStateSet(rwRENDERSTATEZTESTENABLE, 1);
    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, 0);
    RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, 1);
    RwRenderStateSet(rwRENDERSTATESRCBLEND, rwBLENDSRCALPHA);
    RwRenderStateSet(rwRENDERSTATEDESTBLEND, rwBLENDINVSRCALPHA);
    RwRenderStateSet(rwRENDERSTATETEXTUREFILTER, rwFILTERLINEAR);
    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, 0);
    gs_reg_set(1, 0);
    decal_update();
    for (i = 0; i < 256; i++) {
        if (decal_slots[i].alpha) {
            if (decal_slots[i].texture != texture) {
                if (count > 0) {
                    if (rw_im3d_transform((Im3DVertex *)run, count, 0, 1)) {
                        RwIm3DRenderPrimitive(3);
                        RwIm3DEnd();
                    }
                }
                texture = decal_slots[i].texture;
                count = 0;
                run = decal_slots[i].vertices;
                RwRenderStateSet(rwRENDERSTATETEXTURERASTER, (int)texture);
            }
            count += 6;
        } else {
            texture = 0;
        }
    }
    if (count > 0) {
        if (rw_im3d_transform((Im3DVertex *)run, count, 0, 1)) {
            RwIm3DRenderPrimitive(3);
            RwIm3DEnd();
        }
    }
    gs_reg_set(1, 1);
    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, 1);
}

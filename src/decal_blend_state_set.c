/* decal_blend_state_set 0x1df250: UNCHECKED (match_check.py: NO MATCH, 41 words differ, ours 98 words, original
 * 98; the slot's texture is loaded into v0 and copied to s1 where the original loads it straight into s1, which
 * shifts the group loop by a word; 2026-11-20: was a forced match, its register pin dropped by the owner's rule of
 * 2026-11-19). The forced match's notes: written; one register pin nudge.
 * Sets the render states for decals, steps the decal pool (decal_update), then draws the live decals: it walks the
 * 256 slots, groups consecutive slots that share a texture, and draws each group's six-vertex quads as one run of
 * triangles (verified from the words; the render state numbers' meanings are open). A slot with alpha 0 ends the
 * group's texture. The last states are reset (GS setting 1 to 1, render state 8 to 1) on the way out. */
#include "decal.h"
#include "renderware.h"
#include "hud.h"

void decal_blend_state_set(void)
{
    Decal *slot;
    Decal *end;
    void *texture = 0;
    int count = 0;
    DecalVertex *run = 0;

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
    slot = decal_slots;
    end = slot + 256;
    do {
        if (slot->alpha) {
            if (slot->texture != texture) {
                if (count > 0) {
                    if (rw_im3d_transform((Im3DVertex *)run, count, 0, 1)) {
                        RwIm3DRenderPrimitive(3);
                        RwIm3DEnd();
                    }
                }
                texture = slot->texture;
                count = 0;
                run = slot->vertices;
                RwRenderStateSet(rwRENDERSTATETEXTURERASTER, (int)texture);
            }
            count += 6;
        } else {
            texture = 0;
        }
        slot++;
    } while ((int)slot < (int)end);
    if (count > 0) {
        if (rw_im3d_transform((Im3DVertex *)run, count, 0, 1)) {
            RwIm3DRenderPrimitive(3);
            RwIm3DEnd();
        }
    }
    gs_reg_set(1, 1);
    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, 1);
}

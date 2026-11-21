/* decal_blend_state_set 0x1df250: UNCHECKED (match_check.py: NO MATCH, 12 words differ, ours 97 words, original
 * 97; the slot's texture lands in s2 and the vertex count in s1, where the original has them in s1 and s2).
 * Sets the render states for decals, steps the decal pool (decal_update), then draws the live decals: it walks the
 * 256 slots, groups consecutive slots that share a texture, and draws each group's six-vertex quads as one run of
 * triangles (verified from the words; the render state numbers' meanings are open). A slot with alpha 0 ends the
 * group's texture. The last states are reset (GS setting 1 to 1, render state 8 to 1) on the way out.
 * The texture test jumps to a separate block that reads the slot's texture, so that read is kept at the head of
 * that block and reorg fills the transform test's delay slot with it (verified from the words). */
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
            if (slot->texture == texture) goto same_texture;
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
            count += 6;
            goto advanced;
same_texture:
            count += 6;
advanced:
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

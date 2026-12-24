/* atomic_apply_world_lights 0x1521a0: UNCHECKED (match_check.py: NO MATCH, 13 words differ, ours 54 words,
 * original 54; the light flags and the 3 swap v0 and v1, and two floats sit one register off; 2026-11-20: was a
 * forced match, its three register pins dropped by the owner's rule of 2026-11-19). The forced match's notes:
 * pinning the flags mask to $3 gives the original's lw v1/li v0,3/andi v1,v1,3/bne v1,v0, summing in $f1 with the
 * scale and 1/scale in $f12 gives the rest, keeping the sqrt.s volatile holds the 0.0 test below it in $f0, and a
 * do/while (0) around the compute arm 8-aligns the apply label (the original's nop before it).
 * Unless lighting is turned off, finds the atomic's world scale (the length of
 * its inverse matrix's at vector, 1 for a plain matrix) and applies the world lights to its mesh sphere.
 * 2026-11-21: 17 -> 13 from the callees' real return types (gs_reg_set, DIntr/EIntr, RpLightSetColor, RwMatrixInvert).
 */
#include "model_instance.h"
#include "light.h"
#include "renderware.h"

void atomic_apply_world_lights(int unused0, RpAtomic *atomic, int unused2)
{
    RwMatrix inverse;
    RwMatrix *ltm;
    RpGeometry *geometry;
    MeshHeader *mesh;
    float sum;
    float scale;
    int flags;
    float inverse_scale;

    if (atomic_lights_off)
        return;
    geometry = atomic->geometry;
    ltm = RwFrameGetLTM(atomic->frame);
    RwMatrixInvert(&inverse, ltm);
    flags = ltm->flags & 3;
    if (flags != 3)
        goto compute;
    scale = 1.0f;
    inverse_scale = scale;
    goto apply;
invert:
    inverse_scale = 1.0f / scale;
    goto apply;
compute:
    /* A do/while (0) (a nudge: it writes no code of its own) 8-aligns the apply label
     * after it, the original's nop between the bc1t's delay slot and the apply block
     * (inferred). */
    do {
    sum = inverse.at.x * inverse.at.x;
    DEBUG_STUB();
    sum = sum + inverse.at.y * inverse.at.y;
    sum = sum + inverse.at.z * inverse.at.z;
    /* sqrt.s without libm's NaN fallback (verified); volatile keeps the scheduler from
     * hoisting the 0.0 of the test below up over the sum, which the original keeps
     * below it, in $f0 (inferred). */
    __asm__ volatile("sqrt.s %0, %1" : "=f"(scale) : "f"(sum));
    if (0.0f < scale)
        goto invert;
    inverse_scale = scale;
    } while (0);
apply:
    mesh = geometry->mesh;
    world_lights_for_atomic(&inverse,
        (char *)(*(char **)(mesh->record_offset + (int)mesh + 0x18)) + 12, scale, inverse_scale);
}

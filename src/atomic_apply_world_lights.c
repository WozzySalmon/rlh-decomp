/* atomic_apply_world_lights 0x1521a0: byte for byte the original's (match_check.py: MATCH, 2026-12-24, since the
 * length and its inverse are two nested do-while macros, and the plain-matrix arm sets all three floats in one
 * chain).
 * Unless lighting is turned off, finds the atomic's world scale (the length of its inverse matrix's at vector, 1 for
 * a plain matrix) and applies the world lights to its mesh sphere. */
#include "model_instance.h"
#include "light.h"
#include "renderware.h"

static inline float fsqrt_(float x)
{
    float r;

    __asm__("sqrt.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}

static inline float length(const RwV3d *v)
{
    return fsqrt_(v->x * v->x + v->y * v->y + v->z * v->z);
}

void atomic_apply_world_lights(int unused0, RpAtomic *atomic, int unused2)
{
    RwMatrix inverse;
    RwMatrix *ltm;
    RpGeometry *geometry;
    MeshHeader *mesh;
    float sum;
    float scale;
    float inverse_scale;

    if (atomic_lights_off)
        return;
    geometry = atomic->geometry;
    ltm = RwFrameGetLTM(atomic->frame);
    RwMatrixInvert(&inverse, ltm);
    if ((ltm->flags & 3) == 3) {
        inverse_scale = scale = sum = 1.0f;
    } else {
        /* Two do-while (0) macros, one in the other, as RenderWare's vector macros are written (inferred from the
         * order of the blocks). */
        do {
            sum = inverse.at.x * inverse.at.x + inverse.at.y * inverse.at.y + inverse.at.z * inverse.at.z;
            __asm__("sqrt.s %0, %1" : "=f"(scale) : "f"(sum));   /* the FPU's square root, no NaN fallback (verified) */
            do {
                if (scale > 0.0f)
                    inverse_scale = 1.0f / scale;
                else
                    inverse_scale = scale;
            } while (0);
        } while (0);
    }
    mesh = geometry->mesh;
    world_lights_for_atomic(&inverse,
        (char *)(*(char **)(mesh->record_offset + (int)mesh + 0x18)) + 12, scale, inverse_scale);
}

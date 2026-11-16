/* atomic_apply_world_lights 0x1521a0: unless lighting is turned off, finds the atomic's world scale (the length of
 * its inverse matrix's at vector, 1 for a plain matrix) and applies the world lights to its mesh sphere. */
#include "model_instance.h"
#include "light.h"
#include "renderware.h"

void atomic_apply_world_lights(int unused0, RpAtomic *atomic, int unused2)
{
    RwMatrix inverse;
    RwMatrix *ltm;
    RpGeometry *geometry;
    MeshHeader *mesh;
    float scale, inverse_scale, sum;

    if (atomic_lights_off)
        return;
    geometry = atomic->geometry;
    ltm = RwFrameGetLTM(atomic->frame);
    RwMatrixInvert(&inverse, ltm);
    if ((ltm->flags & 3) == 3) {
        scale = 1.0f;
        inverse_scale = scale;
    } else {
        sum = inverse.at.x * inverse.at.x + inverse.at.y * inverse.at.y + inverse.at.z * inverse.at.z;
        /* sqrt.s without libm's NaN fallback (verified) */
        __asm__("sqrt.s %0, %1" : "=f"(scale) : "f"(sum));
        inverse_scale = scale;
        if (0.0f < scale)
            inverse_scale = 1.0f / scale;
    }
    mesh = geometry->mesh;
    world_lights_for_atomic(&inverse,
        (char *)(*(char **)((char *)mesh + mesh->record_offset + 0x18)) + 12, scale, inverse_scale);
}

/* water_free 0x1e6b18: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Destroys a water actor's model (verified: disassembly): when it has a clump with a first atomic, removes the clump from the base world, destroys it, the atomic's geometry and that geometry's first material; then frees all the water grids. */
#include "water.h"
#include "model.h"
#include "renderware.h"
#include "world.h"

void water_free(Actor *actor)
{
    RpAtomic *atomic;
    RpGeometry *geometry;
    void *material;

    if (actor->anim && actor->anim->clump) {
        atomic = model_first_atomic(actor->anim->clump);
        if (atomic) {
            geometry = atomic->geometry;
            material = *geometry->materials;
            RpWorldRemoveClump(*(void **)((char *)&world_sections[31] + 0x64), actor->anim->clump);
            RpClumpDestroy(actor->anim->clump);
            actor->anim->clump = 0;
            if (geometry)
                RpGeometryDestroy(geometry);
            if (material)
                RpMaterialDestroy(material);
        }
    }
    water_grids_free_all();
}

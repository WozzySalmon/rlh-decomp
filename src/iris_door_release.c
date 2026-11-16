/* iris_door_release 0x1b60a8: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Frees an iris door (verified from the disassembly; names inferred): takes the clump's first atomic,
 * and if there is one removes the clump from the base world (section 31), destroys it, forgets it, destroys the atomic's geometry and
 * that geometry's first material; then clears the deform record's in-use flag when the index is below 32. */
#include "iris_door.h"
#include "model.h"
#include "renderware.h"
#include "world.h"

void iris_door_release(Actor *actor)
{
    RpAtomic *atomic = model_first_atomic(actor->anim->clump);
    RpGeometry *geometry;
    void *material;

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
    if ((unsigned int)IRIS_DOOR_INDEX(actor) < 32) {
        IrisDoorDeform *deform = IRIS_DOOR_DEFORM(actor);

        deform->in_use = 0;
    }
}

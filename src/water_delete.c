/* water_delete 0x1e68d0: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Destroys a water actor's model (verified: disassembly): when it has a clump with a first atomic, removes the clump from the base world, destroys it and the atomic's geometry; then stops the grid's two looping sounds (clearing their handles) and frees the grid. */
#include "water.h"
#include "model.h"
#include "renderware.h"
#include "world.h"

void water_delete(Actor *actor)
{
    WaterData *w = WATER_DATA(actor);
    int index = w->grid - 1;
    RpAtomic *atomic;
    RpGeometry *geometry;
    WaterGrid *g;

    if (actor->anim && actor->anim->clump) {
        atomic = model_first_atomic(actor->anim->clump);
        if (atomic) {
            geometry = atomic->geometry;
            RpWorldRemoveClump(*(void **)((char *)&world_sections[31] + 0x64), actor->anim->clump);
            RpClumpDestroy(actor->anim->clump);
            actor->anim->clump = 0;
            if (geometry)
                RpGeometryDestroy(geometry);
        }
    }
    g = &water_grids[index];
    if (g->sound_a) {
        actor_sound_stop(g->sound_a, 0.0f);
        g->sound_a = 0;
    }
    if (g->sound_b) {
        actor_sound_stop(g->sound_b, 0.0f);
        g->sound_b = 0;
    }
    water_grid_free(w->grid);
}

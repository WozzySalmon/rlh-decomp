/* effects_draw_particles 0x17db78: draws `count` of the depth-sorted particles from `first` on: sets the render states for particles (saving the old), clears the "used" bit of every texture, sets it for those the particles use, binds each used texture's raster in turn, submits the batch through the particle pipeline, and restores the states (verified). */
#include "effect.h"
#include "renderware.h"

void effects_draw_particles(DepthEntry **list, int first, int count)
{
    int saved[9];
    DepthEntry *entries;
    int i, n;

    RwRenderStateGet(7, &saved[0]);
    RwRenderStateGet(6, &saved[1]);
    RwRenderStateGet(8, &saved[2]);
    RwRenderStateGet(20, &saved[3]);
    RwRenderStateGet(10, &saved[4]);
    RwRenderStateGet(11, &saved[5]);
    RwRenderStateGet(11, &saved[5]);
    RwRenderStateGet(12, &saved[6]);
    RwRenderStateGet(2, &saved[7]);
    RwRenderStateGet(9, &saved[8]);
    RwRenderStateSet(7, 2);
    RwRenderStateSet(6, 1);
    RwRenderStateSet(8, 0);
    RwRenderStateSet(20, 1);
    RwRenderStateSet(10, 5);
    RwRenderStateSet(11, 6);
    RwRenderStateSet(12, 1);
    RwRenderStateSet(2, 3);
    RwRenderStateSet(9, 2);
    entries = *list + first;
    for (i = 0; i < effect_system.texture_count; i++)
        effect_system.textures[i].flags &= ~1u;
    for (n = 0; n < count; n++) {
        Particle *p = entries[n].particle;
        int tex = p->frames->textures[p->frame];

        effect_system.textures[tex].flags |= 1;
    }
    for (i = 0; i < effect_system.texture_count; i++) {
        EffectTexture *t = &effect_system.textures[i];

        if (t->flags & 1)
            RwRenderStateSet(1, t->raster);
    }
    particle_pipeline_submit(entries, count);
    RwRenderStateSet(7, saved[0]);
    RwRenderStateSet(6, saved[1]);
    RwRenderStateSet(8, saved[2]);
    RwRenderStateSet(20, saved[3]);
    RwRenderStateSet(10, saved[4]);
    RwRenderStateSet(11, saved[5]);
    RwRenderStateSet(12, saved[6]);
    RwRenderStateSet(2, saved[7]);
    RwRenderStateSet(9, saved[8]);
}

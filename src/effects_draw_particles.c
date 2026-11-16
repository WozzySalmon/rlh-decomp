/* effects_draw_particles 0x17db78: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the
 * used-bit loops keep the texture table's base load inside the loop (an empty asm memory barrier stops GCC
 * hoisting it; the bitfield reading does not), the texture loop reads the element through a pointer local so its
 * address adds base plus offset, and the mask as a signed -2 gives addiu where an unsigned view builds lui+ori).
 * Draws `count` of the depth-sorted particles from `first` on: sets the render states for particles (saving the
 * old), clears the "used" bit of every texture, sets it for those the particles use, binds each used texture's
 * raster in turn, submits the batch through the particle pipeline, and restores the states (verified). */
#include "effect.h"
#include "renderware.h"

void effects_draw_particles(DepthEntry **list, int first, int count)
{
    int saved[9];
    DepthEntry *entries;
    int i;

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
    entries = *list;
    entries += first;
    for (i = 0; i < effect_system.texture_count; i++) {
        EffectTexture *t;

        /* nudge: without it GCC hoists effect_system.textures to the loop's head;
           the original reloads it inside (its loop keeps the index, not a pointer) */
        asm volatile("" ::: "memory");
        t = &effect_system.textures[i];
        /* the signed view gives the original's addiu -2 mask (the unsigned one is lui+ori) */
        *(int *)&t->flags &= -2;
    }
    for (i = 0; i < count; i++) {
        Particle *p;
        int tex;

        /* nudge: without it GCC hoists effect_system.textures to the loop's head;
           the original reloads it inside, and schedules it before the frame loads */
        asm volatile("" ::: "memory");
        p = entries[i].particle;
        tex = p->frames->textures[p->frame];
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

/* effects_draw_particles 0x17db78: byte for byte the original's (match_check.py: MATCH, 2026-11-21, since the
 * texture record's used flag is a one-bit field: its stores may then alias the table's pointer, so GCC reloads
 * effect_system.textures inside both loops as the original does; it was 95 words off with a plain flags word).
 * 2026-11-20: was a forced match, its two empty asms dropped by the owner's rule of 2026-11-19.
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

    RwRenderStateGet(rwRENDERSTATESHADEMODE, &saved[0]);
    RwRenderStateGet(rwRENDERSTATEZTESTENABLE, &saved[1]);
    RwRenderStateGet(rwRENDERSTATEZWRITEENABLE, &saved[2]);
    RwRenderStateGet(rwRENDERSTATECULLMODE, &saved[3]);
    RwRenderStateGet(rwRENDERSTATESRCBLEND, &saved[4]);
    RwRenderStateGet(rwRENDERSTATEDESTBLEND, &saved[5]);
    RwRenderStateGet(rwRENDERSTATEDESTBLEND, &saved[5]);
    RwRenderStateGet(rwRENDERSTATEVERTEXALPHAENABLE, &saved[6]);
    RwRenderStateGet(rwRENDERSTATETEXTUREADDRESS, &saved[7]);
    RwRenderStateGet(rwRENDERSTATETEXTUREFILTER, &saved[8]);
    RwRenderStateSet(rwRENDERSTATESHADEMODE, rwSHADEMODEGOURAUD);
    RwRenderStateSet(rwRENDERSTATEZTESTENABLE, 1);
    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, 0);
    RwRenderStateSet(rwRENDERSTATECULLMODE, rwCULLMODECULLNONE);
    RwRenderStateSet(rwRENDERSTATESRCBLEND, rwBLENDSRCALPHA);
    RwRenderStateSet(rwRENDERSTATEDESTBLEND, rwBLENDINVSRCALPHA);
    RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, 1);
    RwRenderStateSet(rwRENDERSTATETEXTUREADDRESS, rwTEXTUREADDRESSCLAMP);
    RwRenderStateSet(rwRENDERSTATETEXTUREFILTER, rwFILTERLINEAR);
    entries = *list;
    entries += first;
    for (i = 0; i < effect_system.texture_count; i++) {
        EffectTexture *t;

        /* the original reloads effect_system.textures inside the loop (its loop keeps the index, not a pointer) */
        t = &effect_system.textures[i];
        t->used = 0;
    }
    for (i = 0; i < count; i++) {
        Particle *p;
        int tex;

        /* the original reloads effect_system.textures inside the loop, before the frame loads */
        p = entries[i].particle;
        tex = p->frames->textures[p->frame];
        effect_system.textures[tex].used = 1;
    }
    for (i = 0; i < effect_system.texture_count; i++) {
        EffectTexture *t = &effect_system.textures[i];

        if (t->used)
            RwRenderStateSet(rwRENDERSTATETEXTURERASTER, t->raster);
    }
    particle_pipeline_submit(entries, count);
    RwRenderStateSet(rwRENDERSTATESHADEMODE, saved[0]);
    RwRenderStateSet(rwRENDERSTATEZTESTENABLE, saved[1]);
    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, saved[2]);
    RwRenderStateSet(rwRENDERSTATECULLMODE, saved[3]);
    RwRenderStateSet(rwRENDERSTATESRCBLEND, saved[4]);
    RwRenderStateSet(rwRENDERSTATEDESTBLEND, saved[5]);
    RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, saved[6]);
    RwRenderStateSet(rwRENDERSTATETEXTUREADDRESS, saved[7]);
    RwRenderStateSet(rwRENDERSTATETEXTUREFILTER, saved[8]);
}

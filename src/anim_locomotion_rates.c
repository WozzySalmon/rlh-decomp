/* anim_locomotion_rates 0x19b7e0: byte for byte the original's (match_check.py: MATCH, 2026-11-12, the one shared
 * return frames behind a goto out (the original's early exit returns the same frames register), and each time
 * value built in its own variable (t = weight x k + c, then t *= rate x FRAME_TIME) so the computation stays
 * before the if (h) call guard; a nudge pins the rec->fade temp to v1).
 * Advances the base hierarchy by the walk rate and the fade one by the run rate (each (weight x k + c) x record rate / 30, from blend weight +0x40 and rate +0x48); returns the fade hierarchy's time (+0xc) in frames (0 with no hierarchy). */
#include "anim_hierarchy.h"

int anim_locomotion_rates(AnimState *anim)
{
    int frames = 0;
    void *instance = anim->instance;
    Hierarchy *h = anim->interp;
    HierarchyRecord *rec;
    float t;

    if (!instance) {
        if (!h)
            goto out;
    } else {
        h = anim_hierarchy(anim);
    }
    if (h)
        rec = anim_hierarchy_record_find(h);
    t = anim->blend_weight * 1.1052632f + 1.0f;
    t *= anim->rate * FRAME_TIME;
    if (h)
        RtAnimInterpolatorAddAnimTime(rec->base, t);
    t = anim->blend_weight * 0.525f + 0.475f;
    t *= anim->rate * FRAME_TIME;
    if (h) {
        RtAnimInterpolatorAddAnimTime(rec->fade, t);
        {
            /* nudge: the original loads rec->fade into v1; this short temp takes v0 otherwise. */
            register Hierarchy *fade asm("$3") = rec->fade;
            frames = (int)(fade->time / FRAME_TIME);
        }
    }
out:
    return frames;
}

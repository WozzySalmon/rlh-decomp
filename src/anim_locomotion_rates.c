/* anim_locomotion_rates 0x19b7e0: advances the base hierarchy by the walk rate and the fade one by the run rate (each (weight x k + c) x record rate / 30, from blend weight +0x40 and rate +0x48); returns the fade hierarchy's time (+0xc) in frames (0 with no hierarchy). */
#include "anim_hierarchy.h"

int anim_locomotion_rates(AnimState *anim)
{
    int frames = 0;
    void *instance = anim->instance;
    Hierarchy *h = anim->interp;
    HierarchyRecord *rec = 0;

    if (!instance && !h)
        return 0;
    if (instance)
        h = anim_hierarchy(anim);
    if (h)
        rec = anim_hierarchy_record_find(h);
    if (h)
        RtAnimInterpolatorAddAnimTime(rec->base,
            (anim->blend_weight * 1.1052632f + 1.0f) * (anim->rate * FRAME_TIME));
    if (h) {
        RtAnimInterpolatorAddAnimTime(rec->fade,
            (anim->blend_weight * 0.525f + 0.475f) * (anim->rate * FRAME_TIME));
        frames = (int)(rec->fade->time / FRAME_TIME);
    }
    return frames;
}

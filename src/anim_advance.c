/* anim_advance 0x19d8d8: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the mode and
 * upper-mode reads moved after the early return, the mode word is read through a long view where the original uses
 * ld, and the upper layer's 'pending 0' block is a goto to a label at the function's tail so both upper tests
 * branch to it).
 * Steps an animation record's two layers by their time steps (a negative step when the mode counts down, bit 4):
 * moves the lower and upper interpolators, clears the playing flags when a play-once clip (mode bit 2) passes its
 * end, and updates the hierarchy's matrices (deferring the upper layer's when an instance is bound and `flag` is
 * 0). */
#include "anim_hierarchy_types.h"
#include "renderware.h"


void anim_advance(AnimState *anim, int flag, float dt, float dt_upper)
{
    int instance = (int)anim->instance;
    Hierarchy *interp = anim->interp, *layer;
    HierarchyRecord *record;
    unsigned int mode, upper_mode;

    if (!instance && !interp)
        return;
    mode = anim->mode;
    upper_mode = anim->upper_mode;
    anim->mode = mode & ~ANIM_BOUND;
    anim->upper_mode = upper_mode & ~ANIM_BOUND;
    if (mode & ANIM_FROM_END)
        dt = -dt;
    if (upper_mode & ANIM_FROM_END)
        dt_upper = -dt_upper;
    if (instance)
        interp = anim_hierarchy(anim);
    if (!interp)
        return;
    record = anim_hierarchy_record_find(interp);
    if (dt != 0.0f) {
        layer = record->base;
        /* the wider view gives the original's 64-bit ld of the mode word (a plain
           view reads it with lw) */
        if ((*(long *)&anim->mode & (ANIM_FRAME_LIMIT | ANIM_FROM_END)) == (ANIM_FRAME_LIMIT | ANIM_FROM_END)) {
            float t = layer->time + dt;

            if (t < 0.0f)
                dt -= t;
        }
        if ((anim->mode & ANIM_FROM_END) || dt < 0.0f)
            RtAnimInterpolatorSubAnimTime(layer, -dt);
        else
            RtAnimInterpolatorAddAnimTime(layer, dt);
        if (anim->mode & ANIM_FRAME_LIMIT) {
            float t = layer->time + dt;

            if (anim->mode & ANIM_FROM_END)
                anim->playing = 0.0f < layer->time;
            else
                anim->playing = t <= layer->anim->duration;
        }
        interp = layer;
    }
    if (!instance || flag)
        RpHAnimHierarchyUpdateMatrices(interp);
    if (!anim->upper_playing) {
        record->upper_pending = 0;
        return;
    }
    /* the original keeps the "pending 0" block at the function's tail, where both
       upper tests jump; a plain return there lays it out inline instead */
    if (dt_upper == 0.0f)
        goto no_upper;
    layer = record->upper;
    if ((anim->upper_mode & ANIM_FROM_END) || dt_upper < 0.0f)
        RtAnimInterpolatorSubAnimTime(layer, -dt_upper);
    else
        RtAnimInterpolatorAddAnimTime(layer, dt_upper);
    if (anim->upper_mode & ANIM_FRAME_LIMIT) {
        float t = layer->time + dt_upper;

        if (anim->upper_mode & ANIM_FROM_END)
            anim->upper_playing = 0.0f <= t;
        else
            anim->upper_playing = t <= layer->anim->duration;
    }
    if (!instance || flag) {
        RpHAnimHierarchyUpdateMatrices(layer);
        return;
    }
    record->upper_pending = 1;
    return;
 no_upper:
    record->upper_pending = 0;
}

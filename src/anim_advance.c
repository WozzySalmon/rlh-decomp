/* anim_advance 0x19d8d8: steps an animation record's two layers by their time steps (a negative step when the mode counts down, bit 4): moves the lower and upper interpolators, clears the playing flags when a play-once clip (mode bit 2) passes its end, and updates the hierarchy's matrices (deferring the upper layer's when an instance is bound and `flag` is 0). */
#include "anim.h"

/* RenderWare's interpolator: +8 the animation (whose +0xc is its
 * duration), +0xc the current time (inferred: RtAnimInterpolator). */
typedef struct StepAnimation { char unknown_00[0x0c]; float duration; } StepAnimation;
typedef struct StepInterp { char unknown_00[0x08]; StepAnimation *anim; float time; } StepInterp;
/* anim_hierarchy_record_find's record: the interpolators of the two layers (+4, +0xc) and a flag that the upper layer's matrices wait (+0x10; inferred). */
typedef struct StepRecord { char unknown_00[0x04]; StepInterp *lower; char unknown_08[0x04]; StepInterp *upper; int upper_pending; } StepRecord;

StepInterp *anim_hierarchy(AnimState *anim);
StepRecord *anim_hierarchy_record_find(StepInterp *interp);
void RtAnimInterpolatorSubAnimTime(StepInterp *interp, float time);
void RtAnimInterpolatorAddAnimTime(StepInterp *interp, float time);
void RpHAnimHierarchyUpdateMatrices(StepInterp *hierarchy);

void anim_advance(AnimState *anim, int flag, float dt, float dt_upper)
{
    int instance = (int)anim->instance;
    StepInterp *interp = anim->interp, *layer;
    StepRecord *record;
    unsigned int mode = anim->mode, upper_mode = anim->upper_mode;

    if (!instance && !interp)
        return;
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
        layer = record->lower;
        if ((anim->mode & (ANIM_FRAME_LIMIT | ANIM_FROM_END)) == (ANIM_FRAME_LIMIT | ANIM_FROM_END)) {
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
    if (!anim->upper_playing || dt_upper == 0.0f) {
        record->upper_pending = 0;
        return;
    }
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
    if (!instance || flag)
        RpHAnimHierarchyUpdateMatrices(layer);
    else
        record->upper_pending = 1;
}

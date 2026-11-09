/* anim_reticle_pose 0x1c1278: UNCHECKED (match_check.py: NO MATCH, 56 words differ, ours 76 words, original 74; the float registers are swapped (closed in $f20, time in $f21) and the branch layout around the clamp differs).
 * Poses a menu model's animation (the hud reticle's) at a time set from `closed` and refreshes the hierarchy's matrices: finds the hierarchy (the instance's, else the interpolator), takes the clip's duration, and with a1 set maps closed to a time of 0 (closed <= 0), the duration (closed >= 1), or closed times an uninitialised float (the original reads a register it never set: inferred from the words; hud_reticle_draw passes 1), with a1 clear clamps closed to 0..duration. Sets the interpolator's time, stores the frame counter as the time x 30 rounded (verified from the words). */
#include "ui_draw.h"
#include "anim_hierarchy_types.h"

void anim_reticle_pose(float closed, MenuModel *model, int a1)
{
    float time;
    float length;
    AnimState *anim = &model->anim;
    Hierarchy *hier = anim->interp;

    if (anim->instance)
        hier = anim_hierarchy(anim);
    if (hier) {
        length = hier->anim->duration;
        if (a1) {
            if (closed <= 0.0f)
                time = 0.0f;
            else if (closed >= 1.0f)
                time = length;
            else
                time = closed * time;
        } else {
            if (closed <= 0.0f)
                time = 0.0f;
            else if (length <= closed)
                time = length;
            else
                time = closed;
        }
        RtAnimInterpolatorSetCurrentTime(hier, time);
        anim->frame = (int)(time * 30.0f + 0.5f);
        RpHAnimHierarchyUpdateMatrices(hier);
    }
}

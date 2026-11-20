/* anim_reticle_pose 0x1c1278: byte for byte the original's (match_check.py: MATCH, 2026-11-20, in plain C; the
 * three register pins it had are no longer needed: the a1 arm is written if (!(closed <= zero)) {...} else
 * time = zero, which gives the original's branch kinds, with closed >= 1 choosing the duration and closed x
 * duration otherwise).
 * Poses a menu model's animation (the hud reticle's) at a time set from `closed` and refreshes the
 * hierarchy's matrices: finds the hierarchy (the instance's, else the interpolator), takes the clip's duration, and with
 * a1 set maps closed to a time of 0 (closed <= 0), the duration (closed >= 1), or closed times the duration (in
 * between), with a1 clear clamps closed to 0..duration. Sets the interpolator's time, stores the frame counter as the
 * time x 30 rounded (verified from the words; an earlier reading here, "closed times an uninitialised float", was
 * wrong: the words copy the duration before the multiply). */
#include "ui_draw.h"
#include "anim_hierarchy_types.h"

void anim_reticle_pose(float closed, MenuModel *model, int a1)
{
    float length;
    float time;
    float zero;
    float scaled;
    AnimState *anim = &model->anim;
    Hierarchy *hier = anim->interp;

    if (anim->instance)
        hier = anim_hierarchy(anim);
    if (hier) {
        length = hier->anim->duration;
        if (a1) {
            zero = 0.0f;
            if (!(closed <= zero)) {
                if (closed >= 1.0f)
                    time = length;
                else
                    time = closed * length;
            } else
                time = zero;
        } else {
            zero = 0.0f;
            if (closed <= zero)
                time = zero;
            else if (length <= closed)
                time = length;
            else
                time = closed;
        }
        RtAnimInterpolatorSetCurrentTime(hier, time);
        scaled = time * 30.0f;
        anim->frame = (int)(scaled + 0.5f);
        RpHAnimHierarchyUpdateMatrices(hier);
    }
}

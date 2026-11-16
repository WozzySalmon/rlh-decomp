/* anim_reticle_pose 0x1c1278: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since the a1 arm is
 * written as time = length then time = closed * time under if (!(closed <= zero)) with the zero case in the else:
 * that gives the original's branch kinds (the old uninitialised read was really the copy of the duration)).
 * Poses a menu model's animation (the hud reticle's) at a time set from `closed` and refreshes the
 * hierarchy's matrices: finds the hierarchy (the instance's, else the interpolator), takes the clip's duration, and with
 * a1 set maps closed to a time of 0 (closed <= 0), the duration (closed >= 1), or closed times the duration (in
 * between), with a1 clear clamps closed to 0..duration. Sets the interpolator's time, stores the frame counter as the
 * time x 30 rounded (verified from the words; the words copy the duration into the time register before the
 * multiply, so the in-between case is closed x duration: an earlier reading here, "closed times an uninitialised
 * float", was wrong). Pinning the three locals is a matching aid and writes no instruction of its own: time in $f20
 * and a zero and the frame sum in $f12/$f0 are where the original keeps them, and no other source shape gave those
 * registers (the 30.0f constant and the sum share $f0, as the original's mul.s $f0,$f20,$f0 does). The a1 arm is
 * written `if (!(closed <= zero)) {...} else time = zero;`: that order gives the original's likely branch first. */
#include "ui_draw.h"
#include "anim_hierarchy_types.h"

void anim_reticle_pose(float closed, MenuModel *model, int a1)
{
    float length;
    register float time asm("$f20");
    register float zero asm("$f12");
    register float scaled asm("$f0");
    AnimState *anim = &model->anim;
    Hierarchy *hier = anim->interp;

    if (anim->instance)
        hier = anim_hierarchy(anim);
    if (hier) {
        length = hier->anim->duration;
        if (a1) {
            zero = 0.0f;
            if (!(closed <= zero)) {
                time = length;
                if (closed >= 1.0f) {
                } else
                    time = closed * time;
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

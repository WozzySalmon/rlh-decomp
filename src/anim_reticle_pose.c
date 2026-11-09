/* anim_reticle_pose 0x1c1278: UNCHECKED (match_check.py: NO MATCH, 1 word differs, ours 74 words, original 74; the
 * second clamp test's branch: ours is a likely branch (bc1tl) where the original has bc1t, and every other word is the
 * original's). Poses a menu model's animation (the hud reticle's) at a time set from `closed` and refreshes the
 * hierarchy's matrices: finds the hierarchy (the instance's, else the interpolator), takes the clip's duration, and with
 * a1 set maps closed to a time of 0 (closed <= 0), the duration (closed >= 1), or closed times an uninitialised float
 * (the original reads a register it never set: inferred from the words; hud_reticle_draw passes 1), with a1 clear clamps
 * closed to 0..duration. Sets the interpolator's time, stores the frame counter as the time x 30 rounded (verified from
 * the words). Pinning the three locals is a matching aid and writes no instruction of its own: time in $f20 and a zero
 * and the frame sum in $f12/$f0 are where the original keeps them, and no other source shape gave those registers
 * (the 30.0f constant and the sum share $f0, as the original's mul.s $f0,$f20,$f0 does). */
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
            if (closed <= zero)
                time = zero;
            else if (closed >= 1.0f)
                time = length;
            else
                time = closed * time;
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

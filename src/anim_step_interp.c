/* anim_step_interp 0x19ae40: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Steps a loop callback's interpolator by `dt`: with a frame counter, `flag` sets its time to counter x dt; with
 * root motion and `flag`, adds dt. */
#include "anim_hierarchy.h"

void anim_step_interp(Hierarchy *interp, AnimState *anim, int flag, float dt)
{
    if (anim->frame) {
        float t = (float)anim->frame * dt;

        if (flag)
            RtAnimInterpolatorSetCurrentTime(interp, t);
    }
    if (anim->root_frame && flag)
        RtAnimInterpolatorAddAnimTime(interp, dt);
}

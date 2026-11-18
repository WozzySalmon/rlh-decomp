/* anim_step_run_rate 0x19af48: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Clears the frame counter and steps by the run rate: (blend weight x 0.525 + 0.475) / 30. The export merges the
 * walk loop callback 0x19af88 after it, written at the end of this file. */
#include "anim_hierarchy.h"
#include "anim_hierarchy_types.h"
#include "anim_walk_cb.h"


void anim_step_run_rate(Hierarchy *interp, AnimState *anim, int flag)
{
    anim->frame = 0;
    anim_step_interp(interp, anim, flag, (anim->blend_weight * 0.525f + 0.475f) * FRAME_TIME);
}

/* anim_step_walk_cb 0x19af88 (no export entry: in anim_step_run_rate's range): the walk loop callback the
 * crossfade binds: steps by the walk rate with flag 1 and returns the interpolator (verified from the words). */
void *anim_step_walk_cb(void *interp, AnimState *anim)
{
    anim_step_walk_rate(interp, anim, 1);
    return interp;
}

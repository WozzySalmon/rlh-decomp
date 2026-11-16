/* anim_step_run_rate 0x19af48: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Clears the frame counter and steps by the run rate: (blend weight x 0.525 + 0.475) / 30. (The export merges the
 * walk loop callback 0x19af88 after it: walk rate with flag 1, returns its first argument; not written here, since
 * a definition would put the new code's address in the crossfade bind's callback.) */
#include "anim_hierarchy.h"
#include "anim_hierarchy_types.h"


void anim_step_run_rate(Hierarchy *interp, AnimState *anim, int flag)
{
    anim->frame = 0;
    anim_step_interp(interp, anim, flag, (anim->blend_weight * 0.525f + 0.475f) * FRAME_TIME);
}

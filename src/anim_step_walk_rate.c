/* anim_step_walk_rate 0x19af08: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Clears the frame counter and steps by the walk rate: (blend weight x 1.1052632 + 1) / 30. */
#include "anim_hierarchy.h"
#include "anim_hierarchy_types.h"


void anim_step_walk_rate(Hierarchy *interp, AnimState *anim, int flag)
{
    anim->frame = 0;
    anim_step_interp(interp, anim, flag, (anim->blend_weight * 1.1052632f + 1.0f) * FRAME_TIME);
}

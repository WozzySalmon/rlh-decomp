/* anim_step_walk_rate 0x19af08: clears the frame counter and steps by the walk rate: (blend weight x 1.1052632 + 1) / 30. */
#include "anim_hierarchy.h"

void anim_step_interp(Hierarchy *interp, AnimState *anim, int flag, float dt);   /* 0x19ae40 */

void anim_step_walk_rate(Hierarchy *interp, AnimState *anim, int flag)
{
    anim->frame = 0;
    anim_step_interp(interp, anim, flag, (anim->blend_weight * 1.1052632f + 1.0f) * FRAME_TIME);
}

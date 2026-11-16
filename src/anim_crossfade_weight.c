/* anim_crossfade_weight 0x19bb00: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * While the crossfade bit (mode 0x10) is set, the blend weight is frame counter / 4, then the blend is applied. */
#include "anim_hierarchy.h"

void anim_crossfade_weight(AnimState *anim)
{
    if (anim->mode & ANIM_CROSSFADE) {
        anim->blend_weight = (float)anim->frame * 0.25f;
        anim_crossfade_apply(anim);
    }
}

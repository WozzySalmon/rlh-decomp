/* anim_upper_weight 0x19bb70: byte for byte the original's (match_check.py: MATCH, 2026-11-17, since the blend it
 * ends with calls the game's anim_upper_blend at 0x19b3d8, named in anim_hierarchy_types.h, in place of this
 * file's own C copy).
 * With an upper layer on (upper mode 0x110), sets the upper blend weight (+0x6c) to
 * counter / 4 while fading in (bit 0x10) or (4 - counter) / 4 fading out, and blends (anim_upper_blend 0x19b3d8,
 * which the export folds into anim_crossfade_apply's range; it is the game's routine, named in
 * anim_hierarchy_types.h, as the project does with every merged routine: until 2026-11-17 this file also held a C
 * copy of it, so the call went to that copy and not to 0x19b3d8). */
#include "anim_hierarchy.h"

void anim_upper_weight(AnimState *anim)
{
    unsigned int upper_mode = anim->upper_mode;

    if (!(upper_mode & ANIM_UPPER_BLEND))
        return;
    if (upper_mode & ANIM_CROSSFADE)
        anim->upper_weight = 0.25f * (float)anim->upper_frame;
    else
        anim->upper_weight = (4.0f - (float)anim->upper_frame) * 0.25f;
    anim_upper_blend(anim);
}

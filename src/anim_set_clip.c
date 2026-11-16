/* anim_set_clip 0x1c11c0: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since the group is read
 * as a ModelRecord from model_records (0x3650c0; fields at +0x44/+0x54) instead of a ModelGroup from model_groups
 * (0x365100)).
 * Sets the lower clip and mode, or the upper ones when mode has 0x80, then binds the clip: frame animations
 * through anim_bind_clip_hierarchy, and (when the group has the +0x14 flag) the upper layer through
 * anim_upper_start or the lower through anim_clip_bind. */
#include "anim.h"
#include "anim_hierarchy_types.h"


void anim_set_clip(AnimState *anim, int clip, int mode)
{
    int upper = mode & 0x80;
    ModelRecord *group;

    if (upper) {
        anim->upper_clip = clip;
        anim->upper_mode = mode;
    } else {
        anim->clip = clip;
        anim->mode = mode;
    }
    group = &model_records[anim->group];
    if (group->frame_anims)
        anim_bind_clip_hierarchy(anim);
    if (group->root_motion) {
        if (upper)
            anim_upper_start(anim);
        else
            anim_clip_bind(anim);
    }
}

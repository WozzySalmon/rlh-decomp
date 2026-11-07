/* anim_set_clip 0x1c11c0: sets the lower clip and mode, or the upper ones when mode has 0x80, then binds the clip: frame animations through anim_bind_clip_hierarchy, and (when the group has the +0x14 flag) the upper layer through anim_upper_start or the lower through anim_clip_bind. */
#include "anim.h"

void anim_bind_clip_hierarchy(AnimState *anim);   /* 0x19cc70 */
void anim_upper_start(AnimState *anim);           /* 0x19c170 */
void anim_clip_bind(AnimState *anim);             /* 0x19be90 */

void anim_set_clip(AnimState *anim, int clip, int mode)
{
    int upper = mode & 0x80;
    ModelGroup *group;

    if (upper) {
        anim->upper_clip = clip;
        anim->upper_mode = mode;
    } else {
        anim->clip = clip;
        anim->mode = mode;
    }
    group = &model_groups[anim->group];
    if (group->frame_anims)
        anim_bind_clip_hierarchy(anim);
    if (group->root_motion) {
        if (upper)
            anim_upper_start(anim);
        else
            anim_clip_bind(anim);
    }
}

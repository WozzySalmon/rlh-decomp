/* anim_init_record 0x19dba0: clears both clip layers of an animation record, finds its root frame (frame id 0x12) and stores the start position as the root's last sampled position. */
#include "anim.h"

void *anim_find_frame_by_id(AnimState *anim, int id);   /* 0x19cf88 */

void anim_init_record(AnimState *anim, RwV3d *start)
{
    anim->clip = 0;
    anim->playing = 0;
    anim->root_frame = anim_find_frame_by_id(anim, 0x12);
    anim->root_pos = *start;
    anim->upper_playing = 0;
    anim->upper_clip = 0;
}

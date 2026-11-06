/* anim_clip_lookup 0x19de48: whether the level registered `clip` for the
 * animation set of model group `group`. */
#include "anim.h"

int anim_clip_lookup(int clip, int group)
{
    int key = model_group_anim_set(group) + (clip << 16);
    int i;

    for (i = 0; i <= clip_table_last; i++)
        if (anim_clip_registry[i].key == key)
            return 1;
    return 0;
}

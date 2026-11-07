/* anim_clip_find 0x19abc0: the registered animation for `clip` of model group `group` (0 when clip is 0 or none), and with `record` non-zero stores the entry's clip record there. */
#include "anim.h"

void *anim_clip_find(int group, int clip, ClipRecord **record)
{
    int key, i;

    if (clip == 0)
        return 0;
    key = model_group_anim_set(group) + (clip << 16);
    for (i = 0; i <= clip_table_last; i++) {
        if (anim_clip_registry[i].key == key) {
            if (record)
                *record = anim_clip_registry[i].record;
            return anim_clip_registry[i].animation;
        }
    }
    return 0;
}

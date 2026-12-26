/* anim_clip_find 0x19abc0: The registered animation for `clip` of model group `group` (0 when clip is 0 or none), and
 * with `record` non-zero stores the entry's clip record there.
 * Written this way to match: the registry walked by a moving ClipEntry pointer (e++, advanced in the loop-back
 * branch's delay slot) instead of an index, which the compiler strength-reduces to the original's addiu 20; the index
 * only counts passes. */
#include "anim.h"

void *anim_clip_find(int group, int clip, ClipRecord **record)
{
    ClipEntry *e;
    int key, i;

    if (clip == 0)
        return 0;
    key = model_group_anim_set(group) + (clip << 16);
    e = anim_clip_registry;
    for (i = 0; i <= clip_table_last; i++, e++) {
        if (e->key == key) {
            if (record)
                *record = e->record;
            return e->animation;
        }
    }
    return 0;
}

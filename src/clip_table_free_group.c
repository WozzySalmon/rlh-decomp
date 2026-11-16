/* clip_table_free_group 0x19bda0: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * frees every clip registry entry that belongs to the model group's animation set (the
 * low 16 bits of the key are the set; verified): destroys its animation when it has one and its size is set, clears the
 * entry's animation and key, and, if the last used entry (clip_table_last) was among them, trims the table. */
#include "anim.h"
#include "renderware.h"

void clip_table_free_group(int group)
{
    int i;
    int trim = 0;
    int set = model_group_anim_set(group);

    for (i = 511; i != -1; i--) {
        ClipEntry *entry = &anim_clip_registry[i];

        if (entry->key != 0 && (entry->key & 0xffff) == set) {
            if (entry->animation != 0 && entry->size != 0)
                RtAnimAnimationDestroy(entry->animation);
            entry->key = 0;
            entry->animation = 0;
            if (i == clip_table_last)
                trim = 1;
        }
    }
    if (trim)
        clip_table_trim();
}

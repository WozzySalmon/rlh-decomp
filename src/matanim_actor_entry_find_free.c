/* matanim_actor_entry_find_free 0x150120: UNCHECKED (match_check.py: NO MATCH, 15 words differ, ours 16 words, original 18; as matanim_flip_entry_find_free, the table is the 0x2c33f8 record's address plus 0x7808; the one-record view matches the words). The first free colour entry (mode 0) from 1 to 15 in the section's matanim_rgbs, -1 when full (verified from the words). */
#include "matanim.h"

int matanim_actor_entry_find_free(int section)
{
    int i;

    for (i = 1; i < 16; i++) {
        if (matanim_rgbs[section][i].mode == 0)
            return i;
    }
    return -1;
}

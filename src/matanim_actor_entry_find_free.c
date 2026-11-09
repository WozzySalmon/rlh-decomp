/* matanim_actor_entry_find_free 0x150120: byte for byte the original's (match_check.py: MATCH, 2026-11-09).
 * The first free colour entry (mode 0) from 1 to 15 in the section's matanim_rgbs, -1 when full (verified from the words).
 * The colour table is reached from the matanim data record's base (verified: the original builds 0x2c33f8 and adds
 * 0x7808 in a second addiu, as a struct member's offset: MatanimRecord, matanim.h). */
#include "matanim.h"

int matanim_actor_entry_find_free(int section)
{
    int i;

    for (i = 1; i < 16; i++) {
        if (MATANIM_RECORD->rgbs[section][i].mode == 0)
            return i;
    }
    return -1;
}

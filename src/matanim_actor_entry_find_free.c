/* matanim_actor_entry_find_free 0x150120: byte for byte the original's (match_check.py: MATCH, 2026-11-09).
 * The first free colour entry (mode 0) from 1 to 15 in the section's matanim_rgbs, -1 when full (verified from the words).
 * The colour table is reached from the matanim data record's base (verified: the original builds 0x2c33f8 and adds
 * 0x7808 in a second addiu, as a struct member's offset); the local view below stands in for the record, which
 * belongs in matanim.h (see the results file). */
#include "matanim.h"

struct MatanimRecord {              /* the matanim data record, based at 0x2c33f8 (verified from the words) */
    char unknown_0000[0x7808];                              /* the stream offset and the slot and UV tables */
    MatanimRgb rgbs[MATANIM_SECTIONS][MATANIM_ENTRIES];     /* +0x7808, the colour-scroll table (matanim_rgbs) */
};

int matanim_actor_entry_find_free(int section)
{
    int i;

    for (i = 1; i < 16; i++) {
        if (((struct MatanimRecord *)&matanim_stream_offset)->rgbs[section][i].mode == 0)
            return i;
    }
    return -1;
}

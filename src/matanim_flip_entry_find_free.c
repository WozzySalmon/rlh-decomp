/* matanim_flip_entry_find_free 0x1500d8: byte for byte the original's (match_check.py: MATCH, 2026-11-09 ).
 * The original reaches the table as the 0x2c33f8 record's address plus 0x4008 in a second addiu: MatanimRecord
 * (matanim.h; pass 2, batches 008 and 027). The first free UV-scroll entry (mode 0) from 1 to 15 in the section's
 * matanim_uvs, -1 when full (verified from the words; the export's note says "texture-flip", the table the words
 * walk is the 0x1c-byte stride one at 0x2c7400). */
#include "matanim.h"

int matanim_flip_entry_find_free(int section)
{
    int i;

    for (i = 1; i < 16; i++) {
        if (MATANIM_RECORD->uvs[section][i].mode == 0)
            return i;
    }
    return -1;
}

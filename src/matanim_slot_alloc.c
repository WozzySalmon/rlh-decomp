/* matanim_slot_alloc 0x150078: UNCHECKED (match_check.py: NO MATCH, 4 words differ, ours 24 words, original 24; the original builds the 0x2c33f8 address first and takes the slot table (+4) from it: the matanim data is one record, see the results file). Finds the first unused entry of the 0x800-entry slot table, marks it used (+0 = 1) with the section in +6, stores its index in the material and returns it; a full table falls out of the loop (verified from the words). */
#include "matanim.h"

int matanim_slot_alloc(void *material, int section)
{
    int i;

    for (i = 0; i < 0x800; i++) {
        if (*(unsigned short *)&matanim_slots[i] == 0) {
            ((unsigned char *)&matanim_slots[i])[6] = section;
            *(unsigned short *)&matanim_slots[i] = 1;
            matanim_set_slot_index(material, i);
            return i;
        }
    }
}

/* matanim_slot_alloc 0x150078: byte for byte the original's (match_check.py: MATCH, 2026-11-09, since
 * matanim_stream_offset is AT_ABS: pass 2, batch 011).
 * Finds the first unused entry of the 0x800-entry slot table, sets its `used` halfword to 1 and its section byte,
 * stores its index in the material and returns it; a full table falls out of the loop (verified from the words).
 * The slot table starts one int after matanim_stream_offset (verified: 0x2c33f8 + 4 = 0x2c33fc) and the original's
 * code reaches it that way. */
#include "matanim.h"

int matanim_slot_alloc(void *material, int section)
{
    int i;
    int *base = &matanim_stream_offset;
    MatanimSlot *slots = (MatanimSlot *)(base + 1);

    for (i = 0; i < 0x800; i++) {
        if (*(unsigned short *)slots[i].used == 0) {
            slots[i].section[0] = section;
            *(unsigned short *)slots[i].used = 1;
            matanim_set_slot_index(material, i);
            return i;
        }
    }
}

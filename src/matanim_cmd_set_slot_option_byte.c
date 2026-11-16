/* matanim_cmd_set_slot_option_byte 0x150898: byte for byte the original's (match_check.py: MATCH, 2026-11-12,
 * since the option byte is stored through a byte pointer to the matanim record (record + slot * 8 + 9), which
 * keeps the original's one addiu and addu v1,v1,v0).
 * Matanim loader command: gets or allocates the material's slot and stores a byte option in it. */
#include "matanim.h"

void matanim_cmd_set_slot_option_byte(void *material, int section, float value)
{
    int slot;

    if (material) {
        if (matanim_get_slot_index(material) == -1)
            matanim_slot_alloc(material, section);
        slot = matanim_get_slot_index(material);
        if (slot >= 0) {
            /* the record's slot table is at +4, a slot 8 bytes, its option byte at +5 (record + slot * 8 + 9) */
            unsigned char *rec = (unsigned char *)MATANIM_RECORD;
            rec[slot * 8 + 9] = (int)value;
        }
    }
}

/* matanim_cmd_set_slot_option_byte 0x150898: matanim loader command: gets or allocates the material's slot and stores a byte option in it. */
#include "matanim.h"

void matanim_cmd_set_slot_option_byte(void *material, int section, float value)
{
    int slot;

    if (material) {
        if (matanim_get_slot_index(material) == -1)
            matanim_slot_alloc(material, section);
        slot = matanim_get_slot_index(material);
        if (slot >= 0)
            matanim_slots[slot].option = (int)value;
    }
}

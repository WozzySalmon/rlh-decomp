/* matanim_cmd_set_actor_entry_value 0x150be0: byte for byte the original's (match_check.py: MATCH, 2026-11-12,
 * since the entry is reached through the matanim data record with its slots base in a register (the header's
 * MATANIM_RECORD and a slots local), and the three steps are a switch, not an if/else chain).
 * Matanim loader command: stores the value as the colour entry's step for red (0), green (1) or blue (2); warns
 * when the material has no entry. */
#include "matanim.h"
#include "system.h"

void matanim_cmd_set_actor_entry_value(void *material, int index, int section, float value)
{
    int slot;
    MatanimSlot *slots;

    if (material == 0)
        return;
    slot = matanim_get_slot_index(material);
    if (slot == -1) {
        debug_printf("WARNING: Anim RGB set without type");
        return;
    }
    slots = MATANIM_RECORD->slots;
    if (slots[slot].actor == 0) {
        debug_printf("WARNING: Anim RGB set without type");
        return;
    }
    switch (index) {
    case 0:
        MATANIM_RECORD->rgbs[section][slots[slot].actor].dr = value;
        break;
    case 1:
        MATANIM_RECORD->rgbs[section][slots[slot].actor].dg = value;
        break;
    case 2:
        MATANIM_RECORD->rgbs[section][slots[slot].actor].db = value;
        break;
    }
}

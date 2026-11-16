/* matanim_cmd_set_flip_time 0x1505e0: byte for byte the original's (match_check.py: MATCH, 2026-11-12, the slot
 * reached through MATANIM_RECORD into a local MatanimSlot pointer, and the UV fields through MATANIM_RECORD->uvs
 * written out at each store).
 * Matanim loader command: sets a UV-scroll timing of the material's entry (kind 0: the least wait and the first
 * countdown, else the random extra wait); warns when the material has no entry. */
#include "matanim.h"
#include "system.h"

void matanim_cmd_set_flip_time(void *material, int which, int section, float time)
{
    int slot;
    MatanimSlot *s;

    if (material == 0)
        return;
    slot = matanim_get_slot_index(material);
    if (slot == -1) {
        debug_printf("WARNING: uv frameskip specified with no type\n");
        return;
    }
    s = &MATANIM_RECORD->slots[slot];
    if (s->flip == 0) {
        debug_printf("WARNING: uv frameskip specified with no type\n");
        return;
    }
    if (which == 0) {
        MATANIM_RECORD->uvs[section][s->flip].delay_min = (int)time;
        MATANIM_RECORD->uvs[section][s->flip].countdown = (int)time;
    } else {
        MATANIM_RECORD->uvs[section][s->flip].delay_range = (int)time;
    }
}

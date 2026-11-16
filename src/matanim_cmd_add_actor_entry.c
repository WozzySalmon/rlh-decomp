/* matanim_cmd_add_actor_entry 0x150b10: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since
 * both tables are reached through the 0x2c33f8 record (MATANIM_RECORD), which lets GCC keep the slot base in s2
 * and reach the colour table at 30724(s2)).
 * Matanim loader command: gets or allocates the material's slot and, if it has no colour entry yet, takes a free
 * one and stores the count (the entry's first halfword). */
#include "matanim.h"

void matanim_cmd_add_actor_entry(void *material, int section, float count)
{
    int slot;
    MatanimSlot *s;

    if (material == 0 || count == 0.0f)
        return;
    slot = matanim_get_slot_index(material);
    if (slot == -1)
        slot = matanim_slot_alloc(material, section);
    s = &MATANIM_RECORD->slots[slot];
    if (s->actor == 0) {
        s->actor = matanim_actor_entry_find_free(section);
        MATANIM_RECORD->rgbs[section][s->actor].mode = (int)count;
    }
}

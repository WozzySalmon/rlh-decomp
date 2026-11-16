/* matanim_cmd_add_flip_entry 0x1503e8: byte for byte the original's (match_check.py: MATCH, 2026-11-12, the tables
 * reached through the MatanimRecord view (slots base + 0x4004), and the memset address built from the section-0
 * entry with the section's byte offset added last).
 * Matanim loader command: gives the material a UV-scroll entry (the slot's "flip" index, table matanim_uvs) of the
 * given mode, unless it has one or the mode is 0. The tables are reached through the 0x2c33f8 record
 * (MatanimRecord, matanim.h; verified: the original builds the slot table's address and adds 0x4004 for the UV
 * table). */
#include "matanim.h"
#include "system.h"

void matanim_cmd_add_flip_entry(void *material, int section, float frames)
{
    int slot;
    MatanimSlot *s;
    char *uv;

    if (material == 0)
        return;
    if (frames == 0.0f)
        return;
    slot = matanim_get_slot_index(material);
    if (slot == -1)
        slot = matanim_slot_alloc(material, section);
    s = &MATANIM_RECORD->slots[slot];
    if (s->flip != 0)
        return;
    s->flip = matanim_flip_entry_find_free(section);
    /* the section's 16 entries are 448 bytes: the original adds the entry's offset to
     * its section-0 row first and the section's offset last (verified: the words). */
    uv = (char *)MATANIM_RECORD->uvs + s->flip * sizeof(MatanimUv);
    memset(uv + section * (MATANIM_ENTRIES * sizeof(MatanimUv)), 0, sizeof(MatanimUv));
    MATANIM_RECORD->uvs[section][s->flip].mode = (int)frames;
}

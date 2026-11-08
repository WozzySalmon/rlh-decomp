/* matanim_cmd_add_flip_entry 0x1503e8: matanim loader command: gives the material a UV-scroll entry (the slot's "flip" index, table matanim_uvs) of the given mode, unless it has one or the mode is 0. */
#include "matanim.h"
#include "system.h"

void matanim_cmd_add_flip_entry(void *material, int section, float frames)
{
    int slot;
    MatanimSlot *s;

    if (material == 0)
        return;
    if (frames == 0.0f)
        return;
    slot = matanim_get_slot_index(material);
    if (slot == -1)
        slot = matanim_slot_alloc(material, section);
    s = &matanim_slots[slot];
    if (s->flip != 0)
        return;
    s->flip = matanim_flip_entry_find_free(section);
    memset(&matanim_uvs[section][s->flip], 0, sizeof(MatanimUv));
    matanim_uvs[section][s->flip].mode = (int)frames;
}

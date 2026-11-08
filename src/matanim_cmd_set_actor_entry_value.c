/* matanim_cmd_set_actor_entry_value 0x150be0: matanim loader command: stores the value as the colour entry's step for red (0), green (1) or blue (2); warns when the material has no entry. */
#include "matanim.h"
#include "system.h"

void matanim_cmd_set_actor_entry_value(void *material, int index, int section, float value)
{
    int slot;
    MatanimRgb *e;

    if (material == 0)
        return;
    slot = matanim_get_slot_index(material);
    if (slot == -1) {
        debug_printf("WARNING: Anim RGB set without type");
        return;
    }
    if (matanim_slots[slot].actor == 0) {
        debug_printf("WARNING: Anim RGB set without type");
        return;
    }
    e = &matanim_rgbs[section][matanim_slots[slot].actor];
    if (index == 1)
        e->dg = value;
    else if (index == 0)
        e->dr = value;
    else if (index == 2)
        e->db = value;
}

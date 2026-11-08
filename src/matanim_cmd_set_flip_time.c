/* matanim_cmd_set_flip_time 0x1505e0: matanim loader command: sets a UV-scroll timing of the material's entry (kind 0: the least wait and the first countdown, else the random extra wait); warns when the material has no entry. */
#include "matanim.h"
#include "system.h"

void matanim_cmd_set_flip_time(void *material, int which, int section, float time)
{
    int slot;
    MatanimUv *uv;

    if (material == 0)
        return;
    slot = matanim_get_slot_index(material);
    if (slot == -1) {
        debug_printf("WARNING: uv frameskip specified with no type\n");
        return;
    }
    if (matanim_slots[slot].flip == 0) {
        debug_printf("WARNING: uv frameskip specified with no type\n");
        return;
    }
    uv = &matanim_uvs[section][matanim_slots[slot].flip];
    if (which == 0) {
        uv->delay_min = (int)time;
        uv->countdown = (int)time;
    } else {
        uv->delay_range = (int)time;
    }
}

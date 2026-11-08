/* matanim_cmd_set_flip_texture 0x1504f0: matanim loader command: sets a UV-scroll step of the material's entry (which 0: du, else dv); warns when the material has no entry. */
#include "matanim.h"
#include "system.h"

void matanim_cmd_set_flip_texture(void *material, int which, int section, float texture)
{
    int slot;
    MatanimSlot *s;

    if (material == 0)
        return;
    slot = matanim_get_slot_index(material);
    if (slot == -1) {
        debug_printf("WARNING: uv scroll specified with no type\n");
        return;
    }
    s = &matanim_slots[slot];
    if (s->flip == 0) {
        debug_printf("WARNING: uv scroll specified with no type\n");
        return;
    }
    if (which == 0)
        matanim_uvs[section][s->flip].du = texture;
    else
        matanim_uvs[section][s->flip].dv = texture;
}

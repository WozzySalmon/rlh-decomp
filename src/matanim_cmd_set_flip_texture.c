/* matanim_cmd_set_flip_texture 0x1504f0: byte for byte the original's (match_check.py: MATCH, 2026-11-12, reached
 * through the matanim data record, whose slots base the original keeps in one register and adds 0x4008 to for the
 * UV entry).
 * Matanim loader command: sets a UV-scroll step of the material's entry (which 0: du, else dv); warns when the
 * material has no entry. The slot table and the UV table are the matanim data record's, reached from one base
 * (`slots`, which the original also adds 0x4008 to for the UV entry; verified). */
#include "matanim.h"
#include "system.h"

void matanim_cmd_set_flip_texture(void *material, int which, int section, float texture)
{
    int slot;
    MatanimSlot *slots;

    if (material == 0)
        return;
    slot = matanim_get_slot_index(material);
    if (slot == -1) {
        debug_printf("WARNING: uv scroll specified with no type\n");
        return;
    }
    slots = MATANIM_RECORD->slots;
    if (slots[slot].flip == 0) {
        debug_printf("WARNING: uv scroll specified with no type\n");
        return;
    }
    if (which == 0)
        MATANIM_RECORD->uvs[section][slots[slot].flip].du = texture;
    else
        MATANIM_RECORD->uvs[section][slots[slot].flip].dv = texture;
}

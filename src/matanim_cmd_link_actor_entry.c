/* matanim_cmd_link_actor_entry 0x150d10: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since
 * both tables are reached through the 0x2c33f8 record (MATANIM_RECORD, with the slot in a local MatanimSlot
 * pointer) and the body stores through the record with the actor from a third actor_list_at call).
 * Matanim loader command: links the colour entry to the light actor (kind 17) whose id word matches the value, or
 * to none; warns when the material has no entry. */
#include "matanim.h"
#include "actor_kind.h"
#include "light.h"
#include "save.h"
#include "system.h"

void matanim_cmd_link_actor_entry(void *material, int section, float id)
{
    int slot, i;
    MatanimSlot *s;

    if (material == 0)
        return;
    slot = matanim_get_slot_index(material);
    if (slot == -1) {
        debug_printf("WARNING: Anim RGB set without type");
        return;
    }
    s = &MATANIM_RECORD->slots[slot];
    if (s->actor == 0) {
        debug_printf("WARNING: Anim RGB set without type");
        return;
    }
    for (i = 0; i < *actor_list_count; i++) {
        if (actor_list_at(&actor_list_pool, i)->kind == KIND_LIGHT &&
            ((LightData *)((char *)actor_list_at(&actor_list_pool, i) + 0x168))->link_id == (int)id) {
            MATANIM_RECORD->rgbs[section][s->actor].light = actor_list_at(&actor_list_pool, i);
            return;
        }
    }
    MATANIM_RECORD->rgbs[section][s->actor].light = 0;
}

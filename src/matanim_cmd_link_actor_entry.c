/* matanim_cmd_link_actor_entry 0x150d10: matanim loader command: links the colour entry to the light actor (kind 17) whose id word matches the value, or to none; warns when the material has no entry. */
#include "matanim.h"
#include "light.h"
#include "save.h"
#include "system.h"

void matanim_cmd_link_actor_entry(void *material, int section, float id)
{
    int slot, i;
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
    for (i = 0; i < *actor_list_count; i++) {
        if (actor_list_at(&actor_list_pool, i)->kind == 17 &&
            ((LightData *)((char *)actor_list_at(&actor_list_pool, i) + 0x168))->link_id == (int)id) {
            e->light = actor_list_at(&actor_list_pool, i);
            return;
        }
    }
    e->light = 0;
}

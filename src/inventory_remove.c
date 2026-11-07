/* inventory_remove 0x1b3c80: removes an item. A weapon (types 0x11e-0x133)
 * is freed and its slot and ammo reserve cleared, the later weapons' orders
 * and the class slots closing up. Another item is refused while its stack
 * count is nonzero; else the later slots move down one. */
#include "inventory.h"
#include "system.h"

void actor_free(Actor *actor);
void *memcpy(void *dst, const void *src, unsigned int size);

void inventory_remove(Weapon *item)
{
    int i, j;

    if ((unsigned int)(item->actor.type - 0x11e) < 0x16) {
        for (i = 0; i < WEAPON_TYPE_COUNT; i++) {
            if (weapon_slots[i] == item) {
                unsigned int order = item->slot;

                for (j = 0; j < 3; j++) {
                    if (weapon_class_slots[j] == inventory_item_slot(item))
                        weapon_class_slots[j] = -1;
                    if ((int)order < weapon_class_slots[j])
                        weapon_class_slots[j]--;
                }
                for (j = 0; j < WEAPON_TYPE_COUNT; j++) {
                    Weapon *w = weapon_slots[j];

                    if (w != 0 && order < w->slot)
                        w->slot--;
                }
                actor_free(&item->actor);
                ammo_reserve[i] = 0;
                weapon_slots[i] = 0;
                return;
            }
        }
    } else {
        for (i = 0; i < INVENTORY_ITEM_SLOTS; i++) {
            if (item_table[i] == item) {
                int n;
                Weapon **last;

                if (item->stack_count != 0)
                    return;
                memcpy(&item_table[i], &item_table[i + 1], (INVENTORY_ITEM_SLOTS - 1 - i) * 4);
                item_table[INVENTORY_ITEM_SLOTS - 1] = 0;
                n = inventory_count();
                if (n - 1 < 0)
                    return;
                last = &item_table[n - 1];
                if (*last == 0)
                    return;
                if ((*last)->actor.kind != 0) {
                    if (n - 1 < 1)
                        return;
                    if ((*last)->actor.type != item_table[n - 2]->actor.type)
                        return;
                }
                *last = 0;
                return;
            }
        }
    }
}

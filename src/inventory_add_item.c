/* inventory_add_item 0x1b3bd8: puts an item in the inventory. One of a type
 * already held only raises that item's stack count and the new one is told
 * message 0x12 (returns 0); else it takes the first free slot and is
 * returned, 0 if the table is full. */
#include "inventory.h"
#include "gameplay.h"

Weapon *inventory_add_item(Weapon *item)
{
    Weapon *have = inventory_find_item(item->kind);
    int i;

    if (have) {
        have->stack_count++;
        actor_send_message(&item->actor, 0, 0x12, 0, 0);
        return 0;
    }
    for (i = 0; i < INVENTORY_ITEM_SLOTS; i++) {
        if (item_table[i] == 0) {
            item_table[i] = inventory_take(item);
            return item_table[i];
        }
    }
    return 0;
}

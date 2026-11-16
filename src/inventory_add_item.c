/* inventory_add_item 0x1b3bd8: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the stack
 * count is reached through a pointer to the item's data block at +0x168, its word at +0x14).
 * Puts an item in the inventory. One of a type
 * already held only raises that item's stack count and the new one is told
 * message 0x12 (returns 0); else it takes the first free slot and is
 * returned, 0 if the table is full. */
#include "inventory.h"
#include "gameplay.h"

Weapon *inventory_add_item(Weapon *item)
{
    Weapon *have = inventory_find_item(item->kind);
    int *data;
    int i;

    if (have) {
        /* stack_count is the word at +0x14 of the item's data block, +0x168 */
        data = (int *)(ACTOR_DATA(have));
        data[0x14 / 4]++;
        actor_send_message(&item->actor, 0, MSG_DELETE, 0, 0);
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

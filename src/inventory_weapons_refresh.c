/* inventory_weapons_refresh 0x178600: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ; from the
 * matching trial).
 * Sends message 39 to every weapon and item the
 * player carries, then message 40 to the one under the menu cursor (the item at item_index while the cursor record is
 * on the item list, else the weapon at weapon_index), falling back to the first one when that slot is empty. */
#include "inventory_menu.h"
#include "actor.h"

void inventory_weapons_refresh(void)
{
    int i;
    int count;
    Weapon *entry;
    InventoryMenu *cursor;

    count = inventory_weapon_count();
    for (i = 0; i < count; i++) {
        entry = inventory_weapon_by_order(i);
        if (entry)
            actor_send_message((Actor *)entry, 0, MSG_UNHIGHLIGHT, 0, 0);
    }
    count = inventory_count();
    for (i = 0; i < count; i++) {
        entry = inventory_item_at(i);
        if (entry)
            actor_send_message((Actor *)entry, 0, MSG_UNHIGHLIGHT, 0, 0);
    }
    cursor = &inventory_menu;
    if (cursor->items_page) {
        entry = inventory_item_at(inventory_menu.item_index);
        if (!entry)
            entry = inventory_item_at(0);
        if (entry)
            actor_send_message((Actor *)entry, 0, MSG_HIGHLIGHT, 0, 0);
    } else {
        entry = inventory_weapon_by_order(cursor->weapon_index);
        if (!entry)
            entry = inventory_weapon_by_order(0);
        if (entry)
            actor_send_message((Actor *)entry, 0, MSG_HIGHLIGHT, 0, 0);
    }
}

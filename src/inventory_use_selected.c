/* inventory_use_selected 0x1772e0: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * On the items or weapons page, chooses the
 * entry under the cursor (inventory_select_item); 0 if none (verified). */
#include "inventory_menu.h"

int inventory_use_selected(void)
{
    Weapon *entry = 0;

    if (MENU_VIEW()->page == MENU_PAGE_ITEMS)
        entry = inventory_item_at(inventory_menu.item_index);
    else if (MENU_VIEW()->page == MENU_PAGE_WEAPONS)
        entry = inventory_weapon_by_order(inventory_menu.weapon_index);
    if (entry)
        return inventory_select_item(&entry->actor);
    return 0;
}

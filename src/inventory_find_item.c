/* inventory_find_item 0x1b41c8: the first item in the item table of this
 * template id (+0x174), 0 if none (stops at the first empty slot). */
#include "inventory.h"

Weapon *inventory_find_item(int type)
{
    int i;

    for (i = 0; i < INVENTORY_ITEM_SLOTS; i++) {
        Weapon *item = inventory_item_at(i);

        if (!item)
            return 0;
        if (item->kind == type)
            return item;
    }
    return 0;
}

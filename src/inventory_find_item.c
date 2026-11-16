/* inventory_find_item 0x1b41c8: byte for byte the original's (match_check.py: MATCH, 2026-11-12, the empty slot
 * leaves the loop by break instead of its own return 0: one exit, the original's shared epilogue).
 * The first item in the item table of this template id (+0x174), 0 if none. Stops at the first empty slot,
 * which leaves the loop by a break (inferred from the words: one exit, the original's shared epilogue). */
#include "inventory.h"

Weapon *inventory_find_item(int type)
{
    int i;
    Weapon *item;

    for (i = 0; i < INVENTORY_ITEM_SLOTS; i++) {
        item = inventory_item_at(i);

        if (!item)
            break;
        if (item->kind == type)
            return item;
    }
    return 0;
}

/* inventory_index_of 0x1b4178: byte for byte the original's (match_check.py: MATCH, 2026-11-08). */
/* inventory_index_of 0x1b4178: the slot (0 to 39) of `item` in the item table, 0 when it is not there (verified:
 * the result is masked to a byte, 0 on a miss). */
#include "inventory.h"

unsigned char inventory_index_of(Weapon *item)
{
    int i;

    for (i = 0; i < INVENTORY_ITEM_SLOTS; i++) {
        if (item == inventory_item_at(i))
            return i;
    }
    return 0;
}

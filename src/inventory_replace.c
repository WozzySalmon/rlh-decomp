/* inventory_replace 0x1b4318: byte for byte the original's (match_check.py: MATCH, 2026-11-08). */
/* inventory_replace 0x1b4318: puts new_item in old_item's place. An old item held more than once (stack_count above
 * 0) stays, and the new one is just added. Otherwise, when an item of the new one's id is already held, the old one
 * is removed and the new one added; when not, the new one is taken into old_item's slot (inferred from the
 * calls; branches and offsets verified). */
#include "inventory.h"

void inventory_replace(Weapon *old_item, Weapon *new_item)
{
    int slot;

    if (old_item->stack_count > 0) {
        inventory_add_item(new_item);
        return;
    }
    if (inventory_find_item(new_item->actor.type) != 0) {
        inventory_remove(old_item);
        inventory_add_item(new_item);
        return;
    }
    slot = inventory_index_of(old_item);
    item_table[slot] = inventory_take(new_item);
}

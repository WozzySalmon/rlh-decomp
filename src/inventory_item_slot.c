/* inventory_item_slot 0x1b4170: the inventory slot recorded in an item (its byte at +0x24c; verified). */
#include "inventory.h"

int inventory_item_slot(Weapon *item)
{
    return item->slot;
}

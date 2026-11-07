/* inventory_item_at 0x1b4110: the item in a slot of the item table. */
#include "inventory.h"

Weapon *inventory_item_at(int slot)
{
    return item_table[slot];
}

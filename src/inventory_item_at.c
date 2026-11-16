/* inventory_item_at 0x1b4110: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * The item in a slot of the item table. */
#include "inventory.h"

Weapon *inventory_item_at(int slot)
{
    return item_table[slot];
}

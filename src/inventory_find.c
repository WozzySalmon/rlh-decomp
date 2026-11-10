/* inventory_find 0x1b4278: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * The held weapon (types 0x11e-0x133) or item of
 * this id, 0 if none. */
#include "inventory.h"

int inventory_find(int item)
{
    if ((unsigned int)(item - 286) < 22)
        return (int)inventory_find_weapon(item);
    return (int)inventory_find_item(item);
}

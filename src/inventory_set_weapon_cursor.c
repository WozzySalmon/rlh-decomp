/* inventory_set_weapon_cursor 0x175dd8: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Sets the weapons list's centre entry. */
#include "inventory_menu.h"

void inventory_set_weapon_cursor(int order)
{
    inventory_menu.weapon_index = order;
}

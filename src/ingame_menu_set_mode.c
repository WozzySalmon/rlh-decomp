/* ingame_menu_set_mode 0x175de8: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Remembers the weapon to equip when the menu closes. */
#include "screen.h"

void ingame_menu_set_mode(struct Actor *weapon)
{
    menu_weapon = weapon;
}

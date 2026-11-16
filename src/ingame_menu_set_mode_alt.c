/* ingame_menu_set_mode_alt 0x175e28: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * The same store as ingame_menu_set_mode, used when an item is chosen. */
#include "screen.h"

void ingame_menu_set_mode_alt(struct Actor *weapon)
{
    menu_weapon = weapon;
}

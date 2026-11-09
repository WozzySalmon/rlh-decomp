/* ingame_menu_mode 0x175e30: byte for byte the original's (match_check.py: MATCH, 2026-11-08). Returns menu_weapon, the
 * weapon the in-game menu remembers (gp-relative word at 0x40ff70; verified). */
#include "ingame_menu.h"

OWN(0x40ff70, struct Actor *menu_weapon);

struct Actor *ingame_menu_mode(void)
{
    return menu_weapon;
}

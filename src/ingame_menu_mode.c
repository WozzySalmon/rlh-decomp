/* ingame_menu_mode 0x175e30: Returns menu_weapon, the weapon the in-game menu remembers (gp-relative word at 0x40ff70;
 * verified). */
#include "ingame_menu.h"


struct Actor *ingame_menu_mode(void)
{
    return menu_weapon;
}

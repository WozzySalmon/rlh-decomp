/* ingame_menu_set_mode 0x175de8: remembers the weapon to equip when the menu closes. */
#include "screen.h"

void ingame_menu_set_mode(struct Actor *weapon)
{
    menu_weapon = weapon;
}

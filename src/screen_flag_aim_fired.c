/* screen_flag_aim_fired 0x172e70: Asks for the in-game menu (ingame_menu_poll opens it). */
#include "screen.h"

void screen_flag_aim_fired(void)
{
    menu_request = 1;
}

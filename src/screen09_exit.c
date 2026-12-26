/* screen09_exit 0x16bec8: Marks the in-game menu down and resets the automap page (verified).
 * Written this way to match: it passes the menu view to automap_close_reset as the original does, and menu_screen_up
 * is AT_ABS: the original builds its address with lui and sw, as the neighbouring screen09_enter's code shows too. */
#include "ingame_menu.h"

void screen09_exit(void)
{
    menu_screen_up = 0;
    automap_close_reset(MENU_VIEW());
}

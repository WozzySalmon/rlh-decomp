/* screen09_exit 0x16bec8: marks the in-game menu down and resets the automap page (verified). */
#include "ingame_menu.h"

void screen09_exit(void)
{
    menu_screen_up = 0;
    MENU_VIEW();
    automap_close_reset();
}

/* screen09_input 0x16be48: the in-game menu screen's update: waits out a
 * cinematic, forces sub-mode 2, then runs the menu input (verified). */
#include "ingame_menu.h"

void screen09_input(void)
{
    if (menu_wait_cinematic) {
        if (cinematic_mode_get())
            return;
        menu_wait_cinematic = 0;
    }
    if (game_sub_mode != 2)
        game_sub_mode = 2;
    ingame_menu_input(MENU_VIEW());
}

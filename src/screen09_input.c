/* screen09_input 0x16be48: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since
 * menu_wait_cinematic is this file's own gp-relative word (OWN, lw/sw off gp), not another file's AT address).
 * The in-game menu screen's update: waits out a
 * cinematic, forces sub-mode 2, then runs the menu input (verified). */
#include "ingame_menu.h"

OWN(0x40fce4, int menu_wait_cinematic);   /* ingame_menu.h names it */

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

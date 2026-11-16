/* screen09_enter 0x16bea0: byte for byte the original's (match_check.py: MATCH, 2026-11-12, adopted).
 * Marks the in-game menu up and opens the automap page (verified). */
#include "ingame_menu.h"

void screen09_enter(void)
{
    menu_screen_up = 1;
    automap_open_screen(MENU_VIEW());
}

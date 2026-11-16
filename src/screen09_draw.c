/* screen09_draw 0x16be28: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Draws the in-game menu (screen 9): ingame_menu_draw of the menu view, made on first use (verified). */
#include "ingame_menu.h"

void screen09_draw(void)
{
    ingame_menu_draw(MENU_VIEW());
}

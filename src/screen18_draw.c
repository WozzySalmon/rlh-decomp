/* screen18_draw 0x16bf60: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Screen 18 draws as screen 9 does (a jump to screen09_draw; verified). */
#include "ui_draw.h"
#include "ingame_menu.h"

void screen18_draw(void)
{
    screen09_draw();
}

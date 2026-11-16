/* screen20_draw: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Draws the screen as the in-game menu does (a jump to screen09_draw; verified from the words, meaning inferred
 * from the port's notes). */
#include "ingame_menu.h"

void screen20_draw(void)
{
    screen09_draw();
}

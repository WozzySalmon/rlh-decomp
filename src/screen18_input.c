/* screen18_input 0x16bf68: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Pops the screen at once (verified). */
#include "screen.h"

void screen18_input(void)
{
    screen_pop();
}

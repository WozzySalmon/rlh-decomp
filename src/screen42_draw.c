/* screen42_draw 0x141e58: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Draws screen 42 as screen 10 (verified: a tail call). */
#include "screen.h"
#include "inventory_menu.h"

void screen42_draw(void)
{
    screen10_draw();
}

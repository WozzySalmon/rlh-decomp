/* gamestate49_cb2 0x100490: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Draw of game state 0x49: draws the sprite of the current slide (verified:
 * a tail call of screen_sprite_draw with the slide index). */
#include "intro.h"

void gamestate49_cb2(void)
{
    screen_sprite_draw(splash_slide);
}

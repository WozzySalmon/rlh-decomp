/* screen03_enter 0x16c9b8: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Entering the brightness screen: clamps the display brightness to 78..178, remembers it
 * (menu_block.brightness.saved), sets the slider's level to (brightness - 78) / 10, and in a level (game_state nonzero) starts the screen
 * tint (verified from the words). */
#include "screen.h"

OWN(0x40fc30, unsigned char black_tint[4]);   /* the tint's colour bytes (verified: gp-relative in the original) */
extern int brightness;                    /* named by the export */

void screen03_enter(void)
{
    int step = 10;                  /* a named local: the game loads the divisor first (without it GCC loads it late, in another register) */
    int value = brightness;

    if (value < 78) {
        value = 78;
        brightness = value;
    }
    if (value >= 179) {
        value = 178;
        brightness = value;
    }
    menu_block.brightness.saved = value;
    menu_block.brightness.level = (value - 78) / step;
    if (game_state != 0)
        game_over_set_state(black_tint[0], black_tint[1], black_tint[2], 10, black_tint[3], 1, 0);
}

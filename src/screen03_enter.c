/* screen03_enter 0x16c9b8: byte for byte the original's (match_check.py: MATCH, 2026-11-08). Entering the brightness screen: clamps the display brightness to 78..178, remembers it
 * (brightness_menu.saved), sets the slider's level to (brightness - 78) / 10, and in a level (game_state nonzero) starts the screen
 * tint (verified from the words). */
#include "screen.h"

OWN(0x40fc30, unsigned char black_tint[4]);   /* byte 0 gp-relative, bytes 1 to 3 through black_tint_tail (as screen03_exit) */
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
    brightness_menu.saved = value;
    brightness_menu.level = (value - 78) / step;
    if (game_state != 0)
        game_over_set_state(black_tint[0], black_tint_tail[0], black_tint_tail[1], 10, black_tint_tail[2], 1, 0);
}

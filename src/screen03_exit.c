/* screen03_exit 0x16ca58: byte for byte the original's (match_check.py: MATCH, 2026-11-08). Leaving the brightness screen: puts back the brightness it was entered with (brightness_saved, the word at
 * +8 of the block screen03_input keeps its level in), and in a level (game_state nonzero) starts the screen tint
 * closing (verified from the words). */
#include "screen.h"

OWN(0x40fc30, unsigned char black_tint[4]);   /* the tint: byte 0 is read gp-relative, bytes 1 to 3 with an address built from lui (the game reaches them as a second name: black_tint_tail) */
OWN(0x410660, int brightness);             /* the display brightness, 78 to 178 (named by the export) */

void screen03_exit(void)
{
    int saved = brightness_saved;
    int in_level = game_state;

    brightness = saved;
    if (in_level != 0)
        game_over_set_state(black_tint[0], black_tint_tail[0], black_tint_tail[1], 10, black_tint_tail[2], 0, 1);
}

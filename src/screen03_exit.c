/* screen03_exit 0x16ca58: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Leaving the brightness screen: puts back the brightness it was entered with (menu_block.brightness.saved, the
 * word at
 * +8 of the block screen03_input keeps its level in), and in a level (game_state nonzero) starts the screen tint
 * closing (verified from the words). */
#include "screen.h"

OWN(0x40fc30, unsigned char black_tint[4]);   /* the tint's colour bytes (verified: gp-relative in the original) */

void screen03_exit(void)
{
    int saved = menu_block.brightness.saved;
    int in_level = game_state;

    brightness = saved;
    if (in_level != 0)
        game_over_set_state(black_tint[0], black_tint[1], black_tint[2], 10, black_tint[3], 0, 1);
}

/* screen14_input 0x1790c0: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Cross starts the black tint out (10 frames) and pops the screen; then the controller check (verified). */
#include "screen.h"

void screen14_input(void)
{
    if (pad_pressed & 0x40) {
        game_over_set_state(black_tint[0], black_tint[1], black_tint[2], 10, black_tint[3], 1, 0);
        screen_pop();
    }
    screen63_input();
}

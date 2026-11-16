/* card_prompt 0x17ba98: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since its four state
 * stores are in text, style, third, fourth order).
 * Opens a memory-card prompt: stamps the clock, and in a level with fewer than 3 screens up starts the screen
 * tint; stores the four arguments. */
#include "screen.h"

void card_prompt(char *text, int style, int c, int d)
{
    char clock[8];

    sceCdReadClock(clock);
    card_prompt_state.clock = clock_accumulate_elapsed();
    card_prompt_state.zero = 0;
    if (game_state != 0 && screen_depth() < 3)
        game_over_set_state(black_tint[0], black_tint[1], black_tint[2], 10, black_tint[3], 0, 1);
    card_prompt_state.text = text;
    card_prompt_state.style = style;
    card_prompt_state.third = c;
    card_prompt_state.fourth = d;
}

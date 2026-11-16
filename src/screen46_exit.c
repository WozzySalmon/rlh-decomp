/* screen46_exit 0x17bb60: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Leaving the memory-card message (screen 0x2e): for a timed message (style 2) waits (a busy loop; the source
 * writes the test twice, an if then a do-while, as the original peeled it) until about 5000 clock units (the clock
 * difference times 0.01 reaches 5000) have passed since it appeared (card_prompt_state.clock); then, in a level
 * (game_state nonzero) with fewer than 3 screens up, starts the screen tint (black_tint over 10 updates, hold 1)
 * (verified from the words; roles inferred). */
#include "screen.h"

/* the clock difference since the prompt appeared, times 0.01, is still under 5000 */
#define CLOCK_WAITING() ((float)({ int d = clock_accumulate_elapsed() - card_prompt_state.clock; d < 0 ? -d : d; }) * 0.01f < 5000.0f)

void screen46_exit(void)
{
    if (card_prompt_state.style == 2) {
        if (CLOCK_WAITING()) {
            do
                ;
            while (CLOCK_WAITING());
        }
    }
    if (game_state != 0 && screen_depth() < 3)
        game_over_set_state(black_tint[0], black_tint[1], black_tint[2], 10, black_tint[3], 1, 0);
}

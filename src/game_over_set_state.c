/* game_over_set_state 0x16ebf0: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since the change
 * decomp-permuter found (2026-11-13; research/permuter/tries/game_over_set_state.c)).
 * Starts the screen tint toward a colour from its seven arguments (verified). */
#include "screen.h"

void game_over_set_state(int r, int g, int b, int frames, int alpha, int hold, int a6)
{
    int mask;
    int a;
    long never;
    int f;

    screen_tint.red = r;
    screen_tint.seventh = a6;
    screen_tint.green = g;
    screen_tint.blue = b;
    /* nudge: the permuter's shape (2026-11-13): values through variables, the stores in loops that run once,
     * for the original's order */
    mask = 0xff;
    f = frames;
    never = 0;
    do {
        screen_tint.frames = f;
        do { } while (never);
        screen_tint.alpha_max = (a = alpha) & mask;
        screen_tint.hold = hold;
    } while (never);
    screen_tint.frames_left = frames;
}

/* game_over_set_state 0x16ebf0: starts the screen tint toward a colour from its seven arguments (verified). */
#include "screen.h"

void game_over_set_state(int r, int g, int b, int frames, int alpha, int hold, int a6)
{
    screen_tint.red = r;
    screen_tint.seventh = a6;
    screen_tint.green = g;
    screen_tint.blue = b;
    screen_tint.frames = frames;
    screen_tint.alpha_max = alpha & 0xff;
    screen_tint.hold = hold;
    screen_tint.frames_left = frames;
}

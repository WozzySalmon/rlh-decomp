/* gamestate4a_cb0 0x1000c8: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * The intro's enter (game state 0x4a): stage 2, image 19, at most 5 seconds,
 * counters zeroed (verified: the stores), then sets sprite slot 19 to the 512x448 screen with the full texture
 * (inferred: screen_sprite_set's arguments; 0,0,1,1 in $f12-$f15). */
#include "intro.h"

void gamestate4a_cb0(void)
{
    intro_stage = 2;
    intro_image = 19;
    intro_stage_seconds = 5;
    intro_unknown_100 = 0;
    state_frame_counter = 0;
    intro_skip_seconds = 0;
    screen_sprite_set(19, 0, 0, 512, 448, 0.0f, 0.0f, 1.0f, 1.0f);
}

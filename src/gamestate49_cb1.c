/* gamestate49_cb1 0x100410: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Update of game state 0x49: after 900 frames, or at once on pad bit 0x40,
 * restarts the frame counter and moves to the next slide (2 to 3 to 4 to 5); from slide 5 it requests game
 * state 0x4a (verified: disassembly; roles inferred). */
#include "intro.h"

void gamestate49_cb1(void)
{
    if (state_frame_counter < 900 && !(pad_pressed & 0x40))
        return;
    state_frame_counter = 0;
    if (splash_slide == 2) {
        splash_slide = 3;
        return;
    }
    if (splash_slide == 3) {
        splash_slide = 4;
        return;
    }
    if (splash_slide == 4) {
        splash_slide = 5;
        return;
    }
    if (splash_slide == 5)
        level_requested = 74;
}

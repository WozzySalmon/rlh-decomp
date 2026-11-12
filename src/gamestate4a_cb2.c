/* gamestate4a_cb2 0x1002c0: byte for byte the original's (match_check.py: MATCH, 2026-11-12, adopted).
 * The intro's draw callback: when the sequence is disabled it pushes screen 62 and
 * restarts the frame counter; then, in any stage but 1 and with fewer than two screens stacked, draws the intro image.
 * In stage 1 it tail-calls the empty routine at 0x100160 (intro_nothing, named by this proposal) and returns.
 * The trailing `return;` is what makes GCC 2.9 tail-call screen_sprite_draw: without it a call that ends the
 * function is a jal followed by the epilogue (verified: the words). */
#include "intro.h"

void gamestate4a_cb2(void)
{
    if (!intro_enabled) {
        screen_push_enter(62, 1);
        state_frame_counter = 0;
    }
    if (intro_stage == 1) {
        intro_nothing();
        return;
    }
    if (intro_image && screen_depth() < 2)
        screen_sprite_draw(intro_image);
    return;
}

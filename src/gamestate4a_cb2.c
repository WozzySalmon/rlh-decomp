/* gamestate4a_cb2 0x1002c0: the intro's draw callback: when the sequence is disabled it pushes screen 62 and
 * restarts the frame counter; then, in any stage but 1 and with fewer than two screens stacked, draws the intro image. */
#include "intro.h"

void gamestate4a_cb2(void)
{
    if (!intro_enabled) {
        screen_push_enter(62, 1);
        state_frame_counter = 0;
    }
    if (intro_stage == 1)
        return;                          /* the original tail-calls an empty routine (0x100160) */
    if (intro_image && screen_depth() < 2)
        screen_sprite_draw(intro_image);
}

/* screen63_input 0x175818: byte for byte the original's (match_check.py: MATCH, 2026-12-24, since it is written
 * plainly: the test that closes the screen stands in both places, and GCC joins them).
 * Watches controller 1. Skipped while the player
 * is hidden in a fade, as the original tests. A controller that is back
 * (status 1) pops screen 0x3f; one that is gone (status 2) clears the pad
 * state, freezes sound and pushes screen 0x3f (verified). */
#include "screen.h"
#include "gameplay.h"

OWN(0x40fc7c, unsigned char screen_count);
OWN(0x40fedc, int controller_state);

void screen63_input(void)
{
    int status;

    if (controlled_actor
        && (!fade_idle() || pad_check_hold)
        && (controlled_actor->flags & 0x200000)
        && game_state != 0)
        return;

    status = pad_status(0);
    if (controller_state == 2) {
        while (status != 1) {
            wait_vblank();
            status = pad_status(0);
        }
        controller_state = 0;
        if (screen_stack[screen_count - 1] == 63) {
            if (screen_count < 2) {
                sound_resume_all(1);
                game_sub_mode = 0;
            }
            screen_pop();
        }
    } else {
        switch (status) {
        case 1:
            if (screen_stack[screen_count - 1] == 63) {
                if (screen_count < 2) {
                    sound_resume_all(1);
                    game_sub_mode = 0;
                }
                screen_pop();
            }
            break;
        case 2:
            pad_clear_button_state(0);
            pad_clear_analog_state(0);
            if (!fade_idle())
                screen_fade(0.0f);
            if (screen_stack[screen_count - 1] != 63) {
                sound_resume_all(1);
                sound_pause_all(1);
                screen_push_enter(63, 1);
            }
            break;
        case 0:
        case 3:
        case 4:
            break;
        }
    }
}

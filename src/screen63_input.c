/* screen63_input 0x175818: watches controller 1. Skipped while the player
 * is hidden in a fade, as the original tests. A controller that is back
 * (status 1) pops screen 0x3f; one that is gone (status 2) clears the pad
 * state, freezes sound and pushes screen 0x3f (verified). */
#include "screen.h"
#include "gameplay.h"

static void pop_controller_screen(void)
{
    if (screen_stack[screen_count - 1] != 63)
        return;
    if (screen_count < 2) {
        sound_resume_all(1);
        game_sub_mode = 0;
    }
    screen_pop();
}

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
        if (status != 1) {
            do {
                wait_vblank();
            } while (pad_status(0) != 1);
        }
        controller_state = 0;
        pop_controller_screen();
        return;
    }
    if ((unsigned int)status >= 5)
        return;
    switch (status) {
    case 1:
        pop_controller_screen();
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
    default:
        break;
    }
}

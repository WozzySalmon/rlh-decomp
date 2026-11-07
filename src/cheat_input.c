/* cheat_input 0x1ad678: the cheat entry's per-update step: holding the
 * chord (buttons 0x60f) arms it, each press is recorded, and at ten it asks
 * cheat_match, runs the cheat's action and resets. Returns 1 while recording. */
#include "cheat.h"

int cheat_input(CheatInput *cheat)
{
    unsigned int pressed;
    int count;
    int ready;

    if (!cheat->armed) {
        ready = 0;
        if (cheat->state == 0 && (pad_buttons & 0x60f) == 0x60f) {
            cheat->state = 2;
            ready = 1;
        }
        if (ready) {
            cheat->count = 0;
            cheat->armed = 1;
        }
        return 0;
    }

    ready = 0;
    if (cheat->state == 1) {
        ready = 1;
    } else if (cheat->state == 2) {
        if ((pad_buttons_high & 0x60f) == 0x60f) {
            cheat->state = 1;
            ready = 1;
        }
    }
    if (!ready)
        return 0;

    count = cheat->count;
    pressed = pad_pressed;
    if (pressed) {
        cheat->presses[count] = pressed;
        count++;
        cheat->count = count;
    }
    if (count != 10)
        return 1;
    if (cheat_match(cheat))
        cheat->entries[cheat->matched]->action();
    cheat_reset(cheat);
    return 0;
}

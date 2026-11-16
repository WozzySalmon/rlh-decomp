/* cheat_input 0x1ad678: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since the pad's 64-bit
 * word at 0x34fec0 is read with one ld (a header proposal: pad_word64), the recording test is an inlined helper,
 * and the early returns are separate stubs (the original's final if (count == 10) { ...; return 0; } return 1;
 * shape)).
 * The cheat entry's per-update step: holding the
 * chord (buttons 0x60f) arms it, each press is recorded, and at ten it asks
 * cheat_match, runs the cheat's action and resets. Returns 1 while recording. */
#include "cheat.h"

/* True while recording; the chord held after arming moves state 2 to 1. */
static inline int cheat_recording(CheatInput *cheat)
{
    if (cheat->state == 1)
        return 1;
    if (cheat->state == 2) {
        if ((pad_word64 & 0x60f00000000ULL) == 0x60f00000000ULL) {
            cheat->state = 1;
            return 1;
        }
    }
    return 0;
}

int cheat_input(CheatInput *cheat)
{
    unsigned int pressed;
    int count;
    int i;
    int ready;

    if (!cheat->armed) {
        if (cheat->state == 0 && (pad_word64 & 0x60f) == 0x60f) {
            cheat->state = 2;
            ready = 1;
        } else
            ready = 0;
        if (ready) {
            cheat->count = 0;
            cheat->armed = 1;
        }
        return 0;
    }

    if (!cheat_recording(cheat))
        return 0;

    count = cheat->count;
    pressed = 0;
    for (i = 13; i >= 0; i--)
        pressed |= pad_pressed;
    if (pressed) {
        cheat->presses[count] = pressed;
        cheat->count = count + 1;
        count++;
    }
    if (count == 10) {
        if (cheat_match(cheat))
            cheat->entries[cheat->matched]->action();
        cheat_reset(cheat);
        return 0;
    }
    return 1;
}

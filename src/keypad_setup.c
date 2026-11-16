/* keypad_setup 0x17ad60: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since the code stored
 * last (decomp-permuter, 2026-11-13)).
 * Sets up the keypad view and stores the actor to tell and the right code; nothing entered yet (verified). */
#include "keypad.h"

void keypad_setup(struct Actor *target, int code)
{
    keypad_view_init();
    keypad.target = target;
    keypad.solved = 0;
    keypad.entered = 0;
    keypad.check_timer = 0.0f;
    keypad.code = code;
}

/* keypad_setup 0x17ad60: Sets up the keypad view and stores the actor to tell and the right code; nothing entered yet
 * (verified).
 * Written this way to match: the code stored last. */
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

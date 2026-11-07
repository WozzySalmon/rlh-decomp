/* keypad_setup 0x17ad60: sets up the keypad view and stores the actor to tell and the right code; nothing entered yet (verified). */
#include "keypad.h"

void keypad_setup(struct Actor *target, int code)
{
    keypad_view_init();
    keypad.target = target;
    keypad.code = code;
    keypad.solved = 0;
    keypad.entered = 0;
    keypad.check_timer = 0.0f;
}

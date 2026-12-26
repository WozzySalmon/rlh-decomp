/* pad_set_large_motor_actuator 0x157cf0: As the small motor, for the second actuator byte (verified).
 * Written this way to match: pad_state is AT_ABS: the original builds its address (lui into v0, load into a0) instead
 * of letting the assembler's small-data macro do it, and the pad copy then waits for the branch's slot. */
#include "input.h"

void pad_set_large_motor_actuator(PadRecord *pad, int level)
{
    if (pad_state == 4 || pad_state == 7) {
        pad->large_motor = level;
        scePadSetActDirect(pad->port, pad->slot, &pad->small_motor);
    }
}

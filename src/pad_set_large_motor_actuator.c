/* pad_set_large_motor_actuator 0x157cf0: as the small motor, for the second actuator byte (verified). */
#include "input.h"

void pad_set_large_motor_actuator(PadRecord *pad, int level)
{
    if (pad_state == 4 || pad_state == 7) {
        pad->large_motor = level;
        scePadSetActDirect(pad->port, pad->slot, &pad->small_motor);
    }
}

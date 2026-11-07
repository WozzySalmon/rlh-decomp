/* pad_set_small_motor_actuator 0x157cb0: in pad modes 4 and 7, stores the small motor's
 * byte and sends the actuator bytes to the pad (verified). */
#include "input.h"

void pad_set_small_motor_actuator(PadRecord *pad, int level)
{
    if (pad_state == 4 || pad_state == 7) {
        pad->small_motor = level;
        scePadSetActDirect(pad->port, pad->slot, &pad->small_motor);
    }
}

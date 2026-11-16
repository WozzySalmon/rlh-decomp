/* pad_set_small_motor_actuator 0x157cb0: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since
 * pad_state is AT_ABS: the original builds its address (lui into v0, load into a0) instead of letting the
 * assembler's small-data macro do it).
 * In pad modes 4 and 7, stores the small motor's
 * byte and sends the actuator bytes to the pad (verified). */
#include "input.h"

void pad_set_small_motor_actuator(PadRecord *pad, int level)
{
    if (pad_state == 4 || pad_state == 7) {
        pad->small_motor = level;
        scePadSetActDirect(pad->port, pad->slot, &pad->small_motor);
    }
}

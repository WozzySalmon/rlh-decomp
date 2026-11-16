/* pad_set_vibration_large 0x1ac8a8: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Unless the port's vibration is off, stores the large motor's level byte and drives the large actuator with it
 * (verified). */
#include "input.h"

void pad_set_vibration_large(int port, int level)
{
    PadPort *p = &pad_ports[port];

    if (p->vibration_off == 0) {
        p->large_level = level;
        pad_set_large_motor_actuator(&pad_actuators[port], level & 0xff);
    }
}

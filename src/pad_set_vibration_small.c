/* pad_set_vibration_small 0x1ac860: Unless the port's vibration is off, stores the small motor's steady flag and
 * drives the small actuator with it as 0 or 1 (verified). */
#include "input.h"

void pad_set_vibration_small(int port, int on)
{
    PadPort *p = &pad_ports[port];

    if (p->vibration_off == 0) {
        p->small_on = on;
        pad_set_small_motor_actuator(&pad_actuators[port], on != 0);
    }
}

/* rumble_small_pulse 0x1ac8f0: keeps the longer of the port's small motor pulse time and `seconds`, counts 1/30 s off it (not below 0), and runs the small motor while time is left or the steady flag is on (verified). */
#include "input.h"

void rumble_small_pulse(int port, float seconds)
{
    PadPort *p = &pad_ports[port];
    float t;
    int on;

    if (p->vibration_off != 0)
        return;
    t = p->small_time;
    if (seconds >= t)
        t = seconds;
    t = t - 0.033333335f;
    if (t < 0.0f)
        t = 0.0f;
    p->small_time = t;
    on = 0;
    if (t == 0.0f) {
        if (p->small_on != 0)
            on = 1;
    } else {
        on = 1;
    }
    pad_set_small_motor_actuator(&pad_actuators[port], on);
}

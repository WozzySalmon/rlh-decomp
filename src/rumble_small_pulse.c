/* rumble_small_pulse 0x1ac8f0: byte for byte the original's (match_check.py: MATCH, 2026-11-12, the counted-down
 * value in a second float local (the original's t keeps its pre-decrement register f1 and the clamp's result is a
 * new pseudo in f0), and the max as an if/else of two arms, which also leaves the dead store of the pre-decrement
 * time for the clamp branch's delay slot).
 * Keeps the longer of the port's small motor pulse time and `seconds`, counts 1/30 s off it (not below 0), and
 * runs the small motor while time is left or the steady flag is on (verified). */
#include "input.h"

void rumble_small_pulse(int port, float seconds)
{
    PadPort *p = &pad_ports[port];
    float t, u;
    int on;

    if (p->vibration_off != 0)
        return;
    if (seconds < p->small_time)
        t = p->small_time;
    else
        t = seconds;
    p->small_time = t;
    u = t - 0.033333335f;
    if (u < 0.0f)
        u = 0.0f;
    p->small_time = u;
    on = 0;
    if (u == 0.0f) {
        if (p->small_on == 0)
            goto out;
    }
    on = 1;
out:
    pad_set_small_motor_actuator(&pad_actuators[port], on);
}

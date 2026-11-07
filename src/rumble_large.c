/* rumble_large 0x1ac990: unless the port's vibration is off, keeps the larger of each large motor figure (time left, peak level, decay) and sets the large actuator to the byte level or the peak, whichever is higher; with time left, counts 1/30 s off and the decay off the peak, and at the end resets to idle (-1.0 time); with no time, writes the stored byte (verified). */
#include "input.h"
#include "weapon.h"

void rumble_large(int port, int level, float seconds, float decay)
{
    PadPort *p = &pad_ports[port];
    float t, peak, lv, f, d;

    if (p->vibration_off != 0)
        return;
    t = p->large_time;
    if (t < 0.0f)
        t = 0.0f;
    if (seconds < t)
        seconds = t;
    p->large_time = seconds;
    f = (float)level;
    peak = p->large_level_f;
    if (f < peak)
        f = peak;
    p->large_level_f = f;
    d = p->large_decay;
    if (decay < d)
        decay = d;
    p->large_decay = decay;
    if (seconds != 0.0f) {
        lv = (float)p->large_level;
        if (lv < f)
            lv = f;
        pad_set_large_motor_actuator(&pad_actuators[port], (int)lv);
        {
            float rest = p->large_level_f - p->large_decay;
            float left = p->large_time - 0.033333335f;

            p->large_time = left;
            if (rest < 0.0f)
                rest = 0.0f;
            p->large_level_f = rest;
            if (left <= 0.0f) {
                p->large_decay = 0;
                p->large_time = -1.0f;
                p->large_level_f = 0;
            }
        }
    } else {
        pad_set_large_motor_actuator(&pad_actuators[port], p->large_level);
    }
}

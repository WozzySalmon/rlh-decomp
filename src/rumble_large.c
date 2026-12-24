/* rumble_large 0x1ac990: UNCHECKED (match_check.py: NO MATCH, 13 words differ, ours 100 words, original 100; written
 * plainly; only the port's pointer is left: the original keeps it in v1 and copies it to s0 for the part after the
 * call, where ours is in s0 throughout).
 * Unless the port's vibration is off, keeps the larger of each large motor figure (time left, peak level, decay)
 * and sets the large actuator to the byte level or the peak, whichever is higher; with time left, counts 1/30 s
 * off and the decay off the peak, and at the end resets to idle (-1.0 time); with no time, writes the stored byte
 * (verified). */
#include "input.h"
#include "weapon.h"

#define LARGER(a, b) ((a) < (b) ? (b) : (a))
static __inline__ float larger(float a, float b)
{
    return a < b ? b : a;
}

void rumble_large(int port, int level, float seconds, float decay)
{
    PadPort *p = &pad_ports[port];

    if (p->vibration_off != 0)
        return;
    p->large_time = larger(p->large_time, 0.0f);
    p->large_time = seconds = LARGER(seconds, p->large_time);
    p->large_level_f = larger((float)level, p->large_level_f);
    p->large_decay = larger(decay, p->large_decay);
    if (seconds != 0.0f) {
        float byte_level = (float)p->large_level;

        pad_set_large_motor_actuator(&pad_actuators[port], (int)LARGER(byte_level, p->large_level_f));
        p->large_time -= 0.033333335f;
        p->large_level_f = LARGER(p->large_level_f - p->large_decay, 0.0f);
        if (p->large_time <= 0.0f) {
            p->large_time = -1.0f;
            p->large_level_f = 0.0f;
            p->large_decay = 0.0f;
        }
    } else {
        pad_set_large_motor_actuator(&pad_actuators[port], p->large_level);
    }
}

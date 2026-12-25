/* rumble_large 0x1ac990: byte for byte the original's (match_check.py: MATCH, 2026-12-24, the port's record looked
 * up through an inline helper at each use, then kept in one pointer for the rest).
 * Unless the port's vibration is off, keeps the larger of each large motor figure (time left,
 * peak level, decay) and sets the large actuator to the byte level or the peak, whichever is higher; with time left,
 * counts 1/30 s off and the decay off the peak, and at the end resets to idle (-1.0 time); with no time, writes the
 * stored byte (verified). */
#include "input.h"
#include "weapon.h"

#define LARGER(a, b) ((a) < (b) ? (b) : (a))

static __inline__ float larger(float a, float b)
{
    return a < b ? b : a;
}

/* the port's record, looked up again at each use (inferred: the original has the pointer in two registers, one after the
 * other, which this gives) */
static __inline__ PadPort *pad_port(int port)
{
    PadPort *p = pad_ports;

    p += port;
    return p;
}

void rumble_large(int port, int level, float seconds, float decay)
{
    PadPort *first = &pad_ports[port];
    PadPort *p;

    if (first->vibration_off != 0)
        return;
    pad_port(port)->large_time = larger(pad_port(port)->large_time, 0.0f);
    pad_port(port)->large_time = seconds = LARGER(seconds, pad_port(port)->large_time);
    pad_port(port)->large_level_f = larger((float)level, pad_port(port)->large_level_f);
    pad_port(port)->large_decay = larger(decay, pad_port(port)->large_decay);
    p = pad_port(port);
    if (p->large_time != 0.0f) {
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

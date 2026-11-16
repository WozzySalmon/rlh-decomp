/* rumble_large 0x1ac990: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since the values the
 * original keeps in fresh registers are fresh variables (max by ?:, the clamped time stored first), a second
 * pointer q is kept apart from p by an empty asm that sets p, and the peak and decay are pinned to $f1 and $f2).
 * Unless the port's vibration is off, keeps the larger of each large motor figure (time left, peak level, decay)
 * and sets the large actuator to the byte level or the peak, whichever is higher; with time left, counts 1/30 s
 * off and the decay off the peak, and at the end resets to idle (-1.0 time); with no time, writes the stored byte
 * (verified). */
#include "input.h"
#include "weapon.h"

void rumble_large(int port, int level, float seconds, float decay)
{
    PadPort *p = &pad_ports[port];
    PadPort *q;
    float t, m, peak, lv, f, f2, d, d2;

    if (p->vibration_off != 0)
        return;
    t = p->large_time;
    m = (t < 0.0f) ? 0.0f : t;
    p->large_time = m;
    if (seconds < m)
        seconds = m;
    p->large_time = seconds;
    f = (float)level;
    peak = p->large_level_f;
    f2 = (f < peak) ? peak : f;
    p->large_level_f = f2;
    d = p->large_decay;
    d2 = (decay < d) ? d : decay;
    p->large_decay = d2;
    /* nudge: q is a second pointer to the port that GCC keeps apart from p (the original has p in v1 and a copy in s0
       across the call); the empty asm below sets p while q is live, so the allocator gives them two registers */
    q = p;
    if (seconds != 0.0f) {
        /* nudge: see q above */
        asm volatile("" : "=r"(p) : "0"(p));
        lv = (float)q->large_level;
        pad_set_large_motor_actuator(&pad_actuators[port], (int)((lv < f2) ? f2 : lv));
        {
            register float lf asm("$f1");   /* nudge: the original loads the peak into $f1 */
            register float dd asm("$f2");   /* nudge: and the decay into $f2 */
            float rest, left;

            lf = q->large_level_f;
            dd = q->large_decay;
            rest = lf - dd;
            left = q->large_time - 0.033333335f;

            q->large_time = left;
            if (rest < 0.0f)
                rest = 0.0f;
            q->large_level_f = rest;
            if (left <= 0.0f) {
                q->large_level_f = 0;
                q->large_time = -1.0f;
                q->large_decay = 0;
            }
        }
    } else {
        pad_set_large_motor_actuator(&pad_actuators[port], p->large_level);
    }
}

/* ammo_ballistic_speed 0x14e618: byte for byte the original's (match_check.py: MATCH, 2026-11-12, the angle tests
 * as angle < 1.0f, the step tables masked inside the index, and the root folded into the tail expression give the
 * original's registers).
 * The launch speed that makes a shot at `angle` degrees cover `range`
 * and drop `height` under gravity 9.8 (verified from the disassembly). A near-level target
 * (|height| < 1) has the closed form sqrt(range x 9.8 / sin 2a), 0 below 1 degree; a high target
 * at less than 1 degree straight up is range x sqrt(height x 4.9); else the speed is bisected
 * between 0 and max_speed until the bounds are within 1. */
#include "ammo.h"
#include "maths.h"

float ammo_ballistic_speed(float max_speed, float range, float angle, float height)
{
    float lo, hi, speed, reach;
    float s, c;
    int idx;

    if (fabsf(height) < 1.0f) {
        if (angle < 1.0f)
            return 0.0f;
        idx = (int)(angle * 2048.0f / 360.0f);
        return vu0_sqrt(range * 9.8f / sin_table[(idx << 1) & 0x7fe]);
    }
    if (angle < 1.0f && 0.0f < height)
        return range * vu0_sqrt(height * 4.9f);

    height = height * 19.6f;
    idx = (int)(angle * 2048.0f / 360.0f);
    s = sin_table[idx & 0x7ff];
    c = cos_table[idx & 0x7ff];
    lo = 0.0f;
    hi = max_speed;
    speed = max_speed;
    do {
        reach = speed * speed * s * s + height;

        if (reach < 0.0f) {
            reach = 0.0f;
        } else {
            reach = speed * c * ((vu0_sqrt(reach) + speed * s) / 9.8f);
        }
        if (range < reach)
            hi = speed;
        else
            lo = speed;
        speed = (lo + hi) * 0.5f;
    } while (1.0f < fabsf(lo - hi));
    return speed;
}

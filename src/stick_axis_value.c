/* stick_axis_value 0x1acef8: a raw stick axis (-128..127) as -1..1: |v| / 127
 * minus a 0.35 dead zone, clamped at 0, over 0.65, with the sign put back. */
#include "input.h"
#include "system.h"

float stick_axis_value(int raw)
{
    double d = (float)raw;      /* the game widens through __extendsfdf2 and takes |d| in double (verified) */
    float v;

    if (d < 0.0)
        d = 0.0 - d;
    v = (float)d * (1.0f / 127.0f) - 0.35f;     /* 0x3c010204 = 1/127 (verified) */
    if (v < 0.0f)
        v = 0.0f;
    v = v / 0.65f;                              /* 0x3f266666 (verified) */
    return raw < 0 ? -v : v;
}

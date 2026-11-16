/* stick_axis_value 0x1acef8: byte for byte the original's (match_check.py: MATCH, 2026-11-15, since the product
 * and the dead-zone subtraction are two statements and the sign is an if with a return in each arm, the positive
 * one first (nudges)).
 * A raw stick axis (-128..127) as -1..1: |v| / 127
 * minus a 0.35 dead zone, clamped at 0, over 0.65, with the sign put back. */
#include "input.h"
#include "system.h"

float stick_axis_value(int raw)
{
    double d = (float)raw;      /* the game widens through __extendsfdf2 and takes |d| in double (verified) */
    float v;

    if (d < 0.0)
        d = 0.0 - d;
    v = (float)d * (1.0f / 127.0f);     /* 0x3c010204 = 1/127 (verified) */
    /* nudge: the product and the dead-zone subtraction are two statements: the original keeps the product in
       v's own register (mul.s f1,f0,f1 at +0x70, then sub.s f1,f1,f2), one expression does not */
    v = v - 0.35f;
    if (v < 0.0f)
        v = 0.0f;
    v = v / 0.65f;                              /* 0x3f266666 (verified) */
    /* nudge: an if with a return in each arm, the positive one first: the original branches to the negative
       arm (bltz at +0x98) and jumps over it after the positive one; the ternary comes out if-converted */
    if (raw >= 0)
        return v;
    return -v;
}

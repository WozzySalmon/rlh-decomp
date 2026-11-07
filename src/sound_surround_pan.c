/* sound_surround_pan 0x1595b0: interpolates sound_pan_table (one row per
 * degree) at `angle` (clamped 0..360); writes the two results to out_a and
 * out_b. The sign flips for degree 359 and the `flip` case are the original's
 * (verified from the disassembly; meaning open). Nothing if either output is 0. */
#include "sound.h"

void sound_surround_pan(int flip, float *out_a, float *out_b, float angle)
{
    float a, frac, a0, a1, b0, b1;
    unsigned int i, next;

    if (out_a == 0 || out_b == 0)
        return;
    a = 0.0f;
    if (0.0f <= angle) {
        a = 360.0f;
        if (angle <= 360.0f)
            a = angle;
    }
    i = (unsigned int)a;
    frac = a - (float)i;
    next = i + 1;
    if (next == 360)
        next = 0;
    a0 = sound_pan_table[i][0];
    a1 = sound_pan_table[i][1];
    b0 = sound_pan_table[next][0];
    b1 = sound_pan_table[next][1];
    if (flip) {
        a0 = -a0;
        a1 = -a1;
        if (i != 359) {
            b0 = -b0;
            b1 = -b1;
        }
    } else if (i == 359) {
        b0 = -b0;
        b1 = -b1;
    }
    *out_a = a0 + frac * (b0 - a0);
    *out_b = a1 + frac * (b1 - a1);
}

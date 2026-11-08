/* curve_vector 0x17dfe8: a vector (key words 0-2 of 16-byte keys: x, y, z, time at +0xc) of a keyframe curve at t, interpolated linearly between the two keys around t, written to out (verified). */
#include "effect.h"

void curve_vector(Curve *curve, float t, float *out)
{
    float *keys = curve->keys;
    int hi = curve->count - 1;
    int lo = 0, mid = 0, m;
    float *k0, *k1, d, r;

    for (;;) {
        m = (unsigned int)(hi + lo) >> 1;
        if (mid == m)
            break;
        mid = m;
        d = t - keys[mid * 4 + 3];
        if (d < 0.0f)
            hi = mid;
        else if (0.0f < d)
            lo = mid;
        else
            break;
    }
    k0 = keys + mid * 4;
    k1 = k0 + 4;
    r = (t - k0[3]) / (k1[3] - k0[3]);
    out[0] = r * (k1[0] - k0[0]) + k0[0];
    out[1] = r * (k1[1] - k0[1]) + k0[1];
    out[2] = r * (k1[2] - k0[2]) + k0[2];
}

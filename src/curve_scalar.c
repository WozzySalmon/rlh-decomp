/* curve_scalar 0x17de60: the value of a keyframe curve (8-byte keys: time, value) at t, found by bisection and interpolated linearly between the two keys around t (verified). */
#include "effect.h"

float curve_scalar(Curve *curve, float t)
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
        d = t - keys[mid * 2];
        if (d < 0.0f)
            hi = mid;
        else if (0.0f < d)
            lo = mid;
        else
            break;
    }
    k0 = keys + mid * 2;
    k1 = k0 + 2;
    r = (t - k0[0]) / (k1[0] - k0[0]);
    return r * (k1[1] - k0[1]) + k0[1];
}

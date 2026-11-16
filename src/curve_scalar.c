/* curve_scalar 0x17de60: byte for byte the original's (match_check.py: MATCH, 2026-11-15, since mid is declared
 * before lo, and the key's second word is read first off an address-taken keys pointer (nudges: the original's
 * addu takes the scaled index first)).
 * The value of a keyframe curve (8-byte keys: time, value) at t, found by bisection and interpolated linearly
 * between the two keys around t (verified). */
#include "effect.h"

float curve_scalar(Curve *curve, float t)
{
    float *keys = curve->keys;
    int hi = curve->count - 1;
    int mid = 0;
    int lo = 0, m;
    float *k0, *k1, d, r;
    float key_value;
    float **kp;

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
    /* nudge: keys' address is taken, so GCC keeps the loop's use of the pointer (a copy) and this one (the load)
       apart, as the original does; and the key's second word is read first, off the pointer expression, which is
       what puts the original's scaled index on the left of its addu (+0x68) instead of the base */
    kp = &keys;
    key_value = (*kp)[mid * 2 + 1];
    k0 = *kp + mid * 2;
    k1 = k0 + 2;
    r = (t - k0[0]) / (k1[0] - k0[0]);
    return r * (k1[1] - key_value) + key_value;
}

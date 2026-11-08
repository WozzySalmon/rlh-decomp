/* curve_range 0x17def8: a random value between the two values (key words 1 and 2 of 12-byte keys: time, a, b) a curve has at t; the random share comes from VU0's R register (vrnext), as the original (verified). */
#include "effect.h"

float curve_range(Curve *curve, float t)
{
    float *keys = curve->keys;
    int hi = curve->count - 1;
    int lo = 0, mid = 0, m;
    float *k0, *k1, d, r;
    float v[4] __attribute__((aligned(16)));

    for (;;) {
        m = (unsigned int)(hi + lo) >> 1;
        if (mid == m)
            break;
        mid = m;
        d = t - keys[mid * 3];
        if (d < 0.0f)
            hi = mid;
        else if (0.0f < d)
            lo = mid;
        else
            break;
    }
    k0 = keys + mid * 3;
    k1 = k0 + 3;
    r = (t - k0[0]) / (k1[0] - k0[0]);
    v[0] = r * (k1[2] - k0[2]) + k0[2];
    v[1] = r * (k1[1] - k0[1]) + k0[1];
    __asm__ __volatile__(
        "lqc2 $vf1, %0\n\t"
        "vrnext.x $vf2, R\n\t"
        "vsubw.x $vf2, $vf2, $vf0\n\t"
        "vsuby.x $vf1, $vf1, $vf1\n\t"
        "vmulx.x $vf3, $vf1, $vf2\n\t"
        "vaddy.x $vf3, $vf3, $vf1\n\t"
        "sqc2 $vf3, %0"
        : "+m"(v));
    return v[0];
}

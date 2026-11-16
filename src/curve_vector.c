/* curve_vector 0x17dfe8: byte for byte the original's (match_check.py: MATCH, 2026-11-15, since the lookup reads
 * the keys through an address-taken pointer and the interpolated key's base is the byte offset added to the
 * address as two integers (nudges)).
 * A vector (key words 0-2 of 16-byte keys: x, y, z, time at +0xc) of a keyframe curve at t, interpolated linearly
 * between the two keys around t, written to out (verified). */
#include "effect.h"

void curve_vector(Curve *curve, float t, float *out)
{
    float *keys = curve->keys;
    int hi = curve->count - 1;
    int mid = 0;
    int lo = 0, m;
    float *k0, *k1, d, r;
    float **kp;

    for (;;) {
        m = (unsigned int)(hi + lo) >> 1;
        if (mid == m)
            break;
        mid = m;
        /* nudge: the lookup reads the keys through the address-taken pointer, as the original's loop does: with
           the plain local GCC keeps one register for it and the interpolated key's base (+0x00..0x18) */
        d = t - (*(kp = &keys))[mid * 4 + 3];
        if (d < 0.0f)
            hi = mid;
        else if (0.0f < d)
            lo = mid;
        else
            break;
    }
    /* nudge: the key's byte offset added to the base address, as two integers: with the pointer on the left of
       the + GCC's fold puts the base first, and the original has the scaled index first (addu v0,v1,t1 at
       +0x68) */
    k0 = (float *)(mid * 16 + (int)keys);
    k1 = k0 + 4;
    r = (t - k0[3]) / (k1[3] - k0[3]);
    out[0] = r * (k1[0] - k0[0]) + k0[0];
    out[1] = r * (k1[1] - k0[1]) + k0[1];
    out[2] = r * (k1[2] - k0[2]) + k0[2];
}

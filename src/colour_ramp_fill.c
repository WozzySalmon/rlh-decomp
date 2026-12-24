/* colour_ramp_fill 0x1e04a0: byte for byte the original's (match_check.py: MATCH, 2026-12-24, since it is four plain
 * loops that work each colour out from the index).
 * Fills ramp[start .. end-1], 16-bit colours, swapping start and end when reversed: each channel (red bits 0-4,
 * green 5-9, blue 10-14, each value >> 3, alpha bit 15, value >> 7) is interpolated from its first to its second
 * value by a running sum of the step (the difference, or 1 when it is not above 0) divided by the length `len`, only
 * when both ends are 0 or more (verified from the words; roles inferred). No compiler nudge. */
#include "fx.h"

void colour_ramp_fill(unsigned short *ramp, int start, int end, int r0, int g0, int b0, int a0, int r1, int g1, int b1, int a1)
{
    int dr, dg, db, da, i, len;

    if (!ramp)
        return;
    if (end < start) {
        int t = start;
        start = end;
        end = t;
    }
    dr = r1 - r0;
    dg = g1 - g0;
    db = b1 - b0;
    da = a1 - a0;
    len = end - start;
    if (dr <= 0)
        dr = 1;
    if (dg <= 0)
        dg = 1;
    if (db <= 0)
        db = 1;
    if (da <= 0)
        da = 1;
    if (r0 >= 0 && r1 >= 0) {
        for (i = 0; i < len; i++)
            ramp[start + i] = (ramp[start + i] & 0xffe0) | ((unsigned short)(r0 + i * dr / len) >> 3);
    }
    if (g0 >= 0 && g1 >= 0) {
        for (i = 0; i < len; i++)
            ramp[start + i] = (ramp[start + i] & 0xfc1f) | (((unsigned short)(g0 + i * dg / len) >> 3) << 5);
    }
    if (b0 >= 0 && b1 >= 0) {
        for (i = 0; i < len; i++)
            ramp[start + i] = (ramp[start + i] & 0x83ff) | (((unsigned short)(b0 + i * db / len) >> 3) << 10);
    }
    if (a0 >= 0 && a1 >= 0) {
        for (i = 0; i < len; i++)
            ramp[start + i] = (ramp[start + i] & 0x7fff) | (((unsigned short)(a0 + i * da / len) >> 7) << 15);
    }
}

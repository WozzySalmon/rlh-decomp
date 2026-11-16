/* colour_ramp_fill 0x1e04a0: UNCHECKED (match_check.py: NO MATCH, 12 words differ, ours 142 words, original 142;
 * the original schedules the `end - start` subtraction right after the first of the four step fix-ups (ours puts
 * it after all four) and sets the divide's zero register before the acc/k/pointer set-up (ours after it); the
 * rest, including every loop body, is word for word).
 * Fills ramp[start .. end-1], 16-bit colours, swapping start and end when reversed: each channel (red bits 0-4,
 * green 5-9, blue 10-14, each value >> 3, alpha bit 15, value >> 7) is interpolated from its first to its second
 * value by a running sum of the step (the difference, or 1 when it is not above 0) divided by the length, only
 * when both ends are 0 or more (verified from the words; roles inferred). The running sum `acc` is pinned to a1
 * (the original's register every loop; the pin writes no instruction) and initialised after i and k, which is what
 * puts the loop set-up in the original's order. */
#include "fx.h"

void colour_ramp_fill(unsigned short *ramp, int start, int end, int r0, int g0, int b0, int a0, int r1, int g1, int b1, int a1)
{
    int dr, dg, db, da, i, k;
    register int acc asm("$5");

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
    if (!(0 < dr)) dr = 1;
    if (!(0 < dg)) dg = 1;
    if (!(0 < db)) db = 1;
    if (!(0 < da)) da = 1;
    end -= start;
    if (r0 >= 0 && r1 >= 0 && end > 0) {
        i = start;
        k = end;
        acc = 0;
        do {
            ramp[i] = (ramp[i] & 0xffe0) | ((unsigned short)(r0 + acc / end) >> 3);
            acc += dr;
            i++;
        } while (--k);
    }
    if (g0 >= 0 && g1 >= 0 && end > 0) {
        i = start;
        k = end;
        acc = 0;
        do {
            ramp[i] = (ramp[i] & 0xfc1f) | (((unsigned short)(g0 + acc / end) >> 3) << 5);
            acc += dg;
            i++;
        } while (--k);
    }
    if (b0 >= 0 && b1 >= 0 && end > 0) {
        i = start;
        k = end;
        acc = 0;
        do {
            ramp[i] = (ramp[i] & 0x83ff) | (((unsigned short)(b0 + acc / end) >> 3) << 10);
            acc += db;
            i++;
        } while (--k);
    }
    if (a0 >= 0 && a1 >= 0 && end > 0) {
        i = start;
        k = end;
        acc = 0;
        do {
            ramp[i] = (ramp[i] & 0x7fff) | (((unsigned short)(a0 + acc / end) >> 7) << 15);
            acc += da;
            i++;
        } while (--k);
    }
}

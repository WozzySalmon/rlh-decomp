/* colour_ramp_fill 0x1e04a0: UNCHECKED (match_check.py: NO MATCH, 8 words differ, ours 142 words, original 142;
 * each of the four preheaders sets the divide's zero register last, `daddu t3,zero,zero`, where the original has
 * it before the pointer add and the acc/k moves: the loop pass hoists that `(set (reg) (const_int 0))` out of the
 * loop body and `emit_insn_before (..., loop_start)` puts it after every preheader statement, so it is the last
 * insn of the preheader's RTL chain and loses the first scheduler's tie to the k and acc moves; the `end - start`
 * subtraction does now sit after the first of the four step fix-ups, in the original's place, through the `len`
 * local, and everything else, every loop body included, is word for word).
 * Fills ramp[start .. end-1], 16-bit colours, swapping start and end when reversed: each channel (red bits 0-4,
 * green 5-9, blue 10-14, each value >> 3, alpha bit 15, value >> 7) is interpolated from its first to its second
 * value by a running sum of the step (the difference, or 1 when it is not above 0) divided by the length `len`,
 * only when both ends are 0 or more (verified from the words; roles inferred). No compiler nudge. */
#include "fx.h"

void colour_ramp_fill(unsigned short *ramp, int start, int end, int r0, int g0, int b0, int a0, int r1, int g1, int b1, int a1)
{
    int dr, dg, db, da, i, k, len;
    int acc;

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
    if (!(0 < dr)) dr = 1;
    if (!(0 < dg)) dg = 1;
    if (!(0 < db)) db = 1;
    if (!(0 < da)) da = 1;
    if (r0 >= 0 && r1 >= 0 && len > 0) {
        i = start;
        k = len;
        acc = 0;
        do {
            ramp[i] = (ramp[i] & 0xffe0) | ((unsigned short)(r0 + acc / len) >> 3);
            acc += dr;
            i++;
        } while (--k);
    }
    if (g0 >= 0 && g1 >= 0 && len > 0) {
        i = start;
        k = len;
        acc = 0;
        do {
            ramp[i] = (ramp[i] & 0xfc1f) | (((unsigned short)(g0 + acc / len) >> 3) << 5);
            acc += dg;
            i++;
        } while (--k);
    }
    if (b0 >= 0 && b1 >= 0 && len > 0) {
        i = start;
        k = len;
        acc = 0;
        do {
            ramp[i] = (ramp[i] & 0x83ff) | (((unsigned short)(b0 + acc / len) >> 3) << 10);
            acc += db;
            i++;
        } while (--k);
    }
    if (a0 >= 0 && a1 >= 0 && len > 0) {
        i = start;
        k = len;
        acc = 0;
        do {
            ramp[i] = (ramp[i] & 0x7fff) | (((unsigned short)(a0 + acc / len) >> 7) << 15);
            acc += da;
            i++;
        } while (--k);
    }
}

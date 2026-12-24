/* sound_surround_pan 0x1595b0: byte for byte the original's (match_check.py: MATCH, 2026-11-13, the two table rows
 * copied as 8-byte structs, the clamp's else arm (a = 0 in the branch delay slot), a separate 360 constant, the
 * p-only and p+q negate arms written as two if/else arms, and next as a byte offset so the scale precedes the
 * wrap's movz).
 * Interpolates sound_pan_table (one row per
 * degree) at `angle` (clamped 0..360); writes the two results to out_a and
 * out_b. The sign flips for degree 359 and the `flip` case are the original's
 * (verified from the disassembly; meaning open). Nothing if either output is 0. */
#include "sound.h"

/* A table row: two floats, copied as one 8-byte block (verified: the
 * original's ldl/ldr copy of the two rows). */
typedef struct PanPair { float x, y; } PanPair;

void sound_surround_pan(int flip, float angle, float *out_a, float *out_b)
{
    PanPair p, q;
    float a, frac;
    unsigned int i, next;

    if (out_a == 0 || out_b == 0)
        return;
    if (0.0f <= angle) {
        if (angle <= 360.0f)
            a = angle;
        else
            a = 360.0f;
    } else {
        a = 0.0f;
    }
    i = (unsigned int)a;
    frac = a - (float)i;
    /* next as a byte offset: the original scales the index before the wrap
     * choice (its sll ahead of the movz; verified from the disassembly). */
    next = (i + 1 == 360) ? 0 : (i + 1) * 8;
    p = *(PanPair *)sound_pan_table[i];
    q = *(PanPair *)((char *)sound_pan_table + next);
    if (flip) {
        if (i == 359) {
            p.x = -p.x;
            p.y = -p.y;
        } else {
            p.x = -p.x;
            p.y = -p.y;
            q.x = -q.x;
            q.y = -q.y;
        }
    } else if (i == 359) {
        q.x = -q.x;
        q.y = -q.y;
    }
    *out_a = p.x + frac * (q.x - p.x);
    *out_b = p.y + frac * (q.y - p.y);
}

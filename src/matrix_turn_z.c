/* matrix_turn_z 0x1b8d08: byte for byte the original's (match_check.py: MATCH, 2026-11-12, the three columns are
 * written out instead of looped, and the scratch copy goes through an 8-aligned twin of RwMatrix so it is ld/sd
 * pairs).
 * Out = in with its x and y rows' columns turned
 * about z by `angle` table steps; the other rows and the w column copied.
 * out may be in: it is copied to the scratch first. The three columns are
 * written out one by one, as the original has them (no loop). */
#include "maths.h"

/* The same 64 bytes as a RwMatrix, 8-aligned, so the copy is ld/sd pairs as
 * in the original. */
typedef struct AlignedMatrix {
    long align8[0];
    RwMatrix matrix;
} AlignedMatrix;

void matrix_turn_z(RwMatrix *out, RwMatrix *in, int angle)
{
    float c = cos_table[angle & TURN_MASK], s = sin_table[angle & TURN_MASK];
    float *o = (float *)out, *m;

    if (out == in) {
        *(AlignedMatrix *)&matrix_turn_scratch = *(AlignedMatrix *)out;
        in = &matrix_turn_scratch;
    }
    m = (float *)in;
    o[0] = m[0] * c + m[4] * s;
    o[4] = m[0] * -s + m[4] * c;
    o[8] = m[8];
    o[12] = m[12];
    o[1] = m[1] * c + m[5] * s;
    o[5] = m[1] * -s + m[5] * c;
    o[9] = m[9];
    o[13] = m[13];
    o[2] = m[2] * c + m[6] * s;
    o[6] = m[2] * -s + m[6] * c;
    o[10] = m[10];
    o[14] = m[14];
    o[3] = m[3];
    o[7] = m[7];
    o[11] = m[11];
    o[15] = m[15];
}

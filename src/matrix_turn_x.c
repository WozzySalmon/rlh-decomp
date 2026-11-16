/* matrix_turn_x 0x1b8a38: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since the three columns
 * are written out instead of looped, and the scratch copy goes through an 8-aligned twin of RwMatrix so it is
 * ld/sd pairs).
 * Out = in with its y and z rows' columns turned
 * about x by `angle` table steps (rows 4..7 and 8..11 mixed); the other rows
 * and the w column copied. out may be in: it is copied to the scratch first.
 * The three columns are written out one by one, as the original has them. */
#include "maths.h"

/* a matrix as an 8-byte aligned block, so the copy is a plain ld / sd run (the original's; inferred) */
typedef struct AlignedMatrix {
    RwMatrix m;
    long align8[0];
} AlignedMatrix;

void matrix_turn_x(RwMatrix *out, RwMatrix *in, int angle)
{
    float c = cos_table[angle & TURN_MASK], s = sin_table[angle & TURN_MASK];
    float *o = (float *)out, *m;

    if (out == in) {
        *(AlignedMatrix *)&matrix_turn_scratch = *(AlignedMatrix *)in;
        in = &matrix_turn_scratch;
    }
    m = (float *)in;
    o[0] = m[0];
    o[4] = m[4] * c + m[8] * s;
    o[8] = m[4] * -s + m[8] * c;
    o[12] = m[12];
    o[1] = m[1];
    o[5] = m[5] * c + m[9] * s;
    o[9] = m[5] * -s + m[9] * c;
    o[13] = m[13];
    o[2] = m[2];
    o[6] = m[6] * c + m[10] * s;
    o[10] = m[6] * -s + m[10] * c;
    o[14] = m[14];
    o[3] = m[3];
    o[7] = m[7];
    o[11] = m[11];
    o[15] = m[15];
}

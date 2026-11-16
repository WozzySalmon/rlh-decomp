/* matrix_rotate_x 0x1b8e70: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * matrix_turn_x with the angle in radians (verified: angle * 2048 / 2pi truncated, masked to the
 * table): out = in with the y and z rows turned about x; the x row and the w column are copied. out may be in: the input is copied to
 * the scratch matrix first (verified from the disassembly). */
#include "maths.h"

/* a matrix as an 8-byte aligned block, so the copy is a plain ld / sd run (the original's; inferred) */
typedef struct AlignedMatrix {
    RwMatrix m;
    long align8[0];
} AlignedMatrix;

void matrix_rotate_x(RwMatrix *out, RwMatrix *in, float angle)
{
    int step = (int)(angle * 2048.0f / 6.2831855f) & TURN_MASK;
    float c = cos_table[step], s = sin_table[step];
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

/* matrix_turn_x 0x1b8a38: out = in with its y and z rows' columns turned
 * about x by `angle` table steps (rows 4..7 and 8..11 mixed); the other rows
 * and the w column copied. out may be in: it is copied to the scratch first. */
#include "maths.h"

void matrix_turn_x(RwMatrix *out, RwMatrix *in, int angle)
{
    float c = cos_table[angle & TURN_MASK], s = sin_table[angle & TURN_MASK];
    float *o = (float *)out, *m;
    int col;

    if (out == in) {
        matrix_turn_scratch = *in;
        in = &matrix_turn_scratch;
    }
    m = (float *)in;
    for (col = 0; col < 3; col++) {
        o[col] = m[col];
        o[4 + col] = m[4 + col] * c + m[8 + col] * s;
        o[8 + col] = m[4 + col] * -s + m[8 + col] * c;
        o[12 + col] = m[12 + col];
    }
    o[3] = m[3];
    o[7] = m[7];
    o[11] = m[11];
    o[15] = m[15];
}

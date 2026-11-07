/* matrix_turn_z 0x1b8d08: out = in with its x and y rows' columns turned
 * about z by `angle` table steps; the other rows and the w column copied.
 * out may be in: it is copied to the scratch first. */
#include "maths.h"

void matrix_turn_z(RwMatrix *out, RwMatrix *in, int angle)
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
        o[col] = m[col] * c + m[4 + col] * s;
        o[4 + col] = m[col] * -s + m[4 + col] * c;
        o[8 + col] = m[8 + col];
        o[12 + col] = m[12 + col];
    }
    o[3] = m[3];
    o[7] = m[7];
    o[11] = m[11];
    o[15] = m[15];
}

/* matrix_turn_y 0x1b8ba0: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since the three columns
 * are written out instead of looped, and the scratch copy goes through an 8-aligned twin of RwMatrix so it is
 * ld/sd pairs (as matrix_turn_z)).
 * Out = in with its x and z columns turned about
 * y by `angle` table steps (the 4x4 taken as rows of four floats; the
 * w column copied). out may be in: it is copied to the scratch first. */
#include "maths.h"

typedef struct AlignedMatrix {
    long align8[0];
    RwMatrix matrix;
} AlignedMatrix;

void matrix_turn_y(RwMatrix *out, RwMatrix *in, int angle)
{
    float c = cos_table[angle & TURN_MASK], s = sin_table[angle & TURN_MASK];
    float *o = (float *)out, *m;

    if (out == in) {
        *(AlignedMatrix *)&matrix_turn_scratch = *(AlignedMatrix *)out;
        in = &matrix_turn_scratch;
    }
    m = (float *)in;
    o[0] = m[0] * c + m[8] * -s;
    o[4] = m[4];
    o[8] = m[0] * s + m[8] * c;
    o[12] = m[12];
    o[1] = m[1] * c + m[9] * -s;
    o[5] = m[5];
    o[9] = m[1] * s + m[9] * c;
    o[13] = m[13];
    o[2] = m[2] * c + m[10] * -s;
    o[6] = m[6];
    o[10] = m[2] * s + m[10] * c;
    o[14] = m[14];
    o[3] = m[3];
    o[7] = m[7];
    o[11] = m[11];
    o[15] = m[15];
}

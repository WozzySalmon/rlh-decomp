/* matrix_scale 0x1b93c8: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Scales the 3x3 rotation part of a matrix by a factor into a destination, copying the rest (the
 * position and the w column); in place (out == in) it only scales the nine floats (verified from the disassembly). */
#include "maths.h"

void matrix_scale(RwMatrix *out, RwMatrix *in, float factor)
{
    float *o = (float *)out, *m = (float *)in;

    if (out != in) {
        o[0] = m[0] * factor;
        o[4] = m[4] * factor;
        o[8] = m[8] * factor;
        o[1] = m[1] * factor;
        o[5] = m[5] * factor;
        o[9] = m[9] * factor;
        o[2] = m[2] * factor;
        o[6] = m[6] * factor;
        o[10] = m[10] * factor;
        o[12] = m[12];
        o[13] = m[13];
        o[14] = m[14];
        o[3] = m[3];
        o[7] = m[7];
        o[11] = m[11];
        o[15] = m[15];
    } else {
        o[0] *= factor;
        o[4] *= factor;
        o[8] *= factor;
        o[1] *= factor;
        o[5] *= factor;
        o[9] *= factor;
        o[2] *= factor;
        o[6] *= factor;
        o[10] *= factor;
    }
}

/* matrix_identity 0x1b7888: byte for byte the original's (match_check.py: MATCH, 2026-11-16, the two constants are
 * locals, and the sixteen stores are in the order that makes the scheduler emit them as the original's).
 * Sets a 4x4 matrix to the identity, every word written as a float (RenderWare's flags and
 * pads included: 0, pad3 1.0).
 * The two constants are locals because the original writes them from registers (mtc1 zero, lui 0x3f80);
 * the sixteen stores are in the order that makes the scheduler emit them as the original's (found by
 * search over orders; the original's source order is not known). */
#include "maths.h"

void matrix_identity(RwMatrix *m)
{
    float *f = (float *)m;
    float zero = 0.0f;
    float one = 1.0f;

    f[7] = zero;
    f[6] = zero;
    f[4] = zero;
    f[3] = zero;
    f[2] = zero;
    f[1] = zero;
    f[14] = zero;
    f[13] = zero;
    f[12] = zero;
    f[11] = zero;
    f[9] = zero;
    f[15] = one;
    f[8] = zero;
    f[10] = one;
    f[5] = one;
    f[0] = one;
}

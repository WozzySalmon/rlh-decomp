/* matrix_copy 0x1b79f8: byte for byte the original's (match_check.py: MATCH, 2026-11-15, since the 16 copies are
 * written out straight (no loop): the original is fully unrolled).
 * Copies 16 floats, one word at a time through the FPU. */
#include "maths.h"

void matrix_copy(void *to, void *from)
{
    float *d = (float *)to, *s = (float *)from;

    d[0] = s[0]; d[1] = s[1]; d[2] = s[2]; d[3] = s[3];
    d[4] = s[4]; d[5] = s[5]; d[6] = s[6]; d[7] = s[7];
    d[8] = s[8]; d[9] = s[9]; d[10] = s[10]; d[11] = s[11];
    d[12] = s[12]; d[13] = s[13]; d[14] = s[14]; d[15] = s[15];
}

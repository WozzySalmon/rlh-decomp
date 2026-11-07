/* matrix_copy 0x1b79f8: copies 16 floats, one word at a time through the FPU. */
#include "maths.h"

void matrix_copy(void *to, void *from)
{
    float *d = (float *)to, *s = (float *)from;
    int i;

    for (i = 0; i < 16; i++)
        d[i] = s[i];
}

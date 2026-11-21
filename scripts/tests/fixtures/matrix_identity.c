/* matrix_identity 0x1b7888: the 4x4 identity, every word written as a
 * float (RenderWare's flags and pads included: 0, and pad3 1.0). */
#include "maths.h"

void matrix_identity(RwMatrix *m)
{
    float (*row)[4] = (float (*)[4])m;
    int i, j;

    for (i = 0; i < 4; i++)
        for (j = 0; j < 4; j++)
            row[i][j] = i == j ? 1.0f : 0.0f;
}

/* matrix_multiply 0x1b8238: out = b x a for affine 4x4 rows (verified): each
 * row i of out is b[i][0] * a.row0 + b[i][1] * a.row1 + b[i][2] * a.row2
 * (+ a.row3 for the position row); the w column is set to 0, 0, 0, 1.0.
 * out may be a or b: the original takes a separate path that reads
 * everything before it stores, the same as the temporary here. */
#include "maths.h"

void matrix_multiply(RwMatrix *out, RwMatrix *a, RwMatrix *b)
{
    float r[4][3];
    float *pa = (float *)a, *pb = (float *)b;
    int i, j;

    for (i = 0; i < 4; i++) {
        float b0 = pb[i * 4], b1 = pb[i * 4 + 1], b2 = pb[i * 4 + 2];
        for (j = 0; j < 3; j++) {
            float x = b0 * pa[j];
            x += b1 * pa[4 + j];
            x += b2 * pa[8 + j];
            if (i == 3)
                x += pa[12 + j];
            r[i][j] = x;
        }
    }
    out->right.x = r[0][0]; out->right.y = r[0][1]; out->right.z = r[0][2];
    out->up.x = r[1][0]; out->up.y = r[1][1]; out->up.z = r[1][2];
    out->at.x = r[2][0]; out->at.y = r[2][1]; out->at.z = r[2][2];
    out->pos.x = r[3][0]; out->pos.y = r[3][1]; out->pos.z = r[3][2];
    *(int *)&out->flags = 0;
    *(int *)&out->pad1 = 0;
    *(int *)&out->pad2 = 0;
    *(float *)&out->pad3 = 1.0f;
}

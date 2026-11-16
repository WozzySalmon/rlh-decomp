/* vec3_components_mul_matrix_transposed 0x1b7978: byte for byte the original's (match_check.py: MATCH, 2026-11-10,
 * adopted).
 * The vector held in three
 * separate floats, times the matrix's rotation transposed (columns as rows);
 * the results go back into the same three floats. */
#include "maths.h"

void vec3_components_mul_matrix_transposed(float *x, float *y, float *z, RwMatrix *m)
{
    float a = *x, b = *y, c = *z;

    *x = a * m->right.x + b * m->right.y + c * m->right.z;
    *y = a * m->up.x + b * m->up.y + c * m->up.z;
    *z = a * m->at.x + b * m->at.y + c * m->at.z;
}

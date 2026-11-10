/* vec3_mul_matrix_transposed 0x1b78e0: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * v dotted with each of the matrix's
 * first three rows (the transposed rotation of v; no translation). */
#include "maths.h"

void vec3_mul_matrix_transposed(RwV3d *v, RwMatrix *m, RwV3d *out)
{
    out->x = v->x * m->right.x + v->y * m->right.y + v->z * m->right.z;
    out->y = v->x * m->up.x + v->y * m->up.y + v->z * m->up.z;
    out->z = v->x * m->at.x + v->y * m->at.y + v->z * m->at.z;
}

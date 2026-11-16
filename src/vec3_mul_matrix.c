/* vec3_mul_matrix 0x1b7458: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Out = v times the matrix's three rows plus its position row (a point through a 4x4, row vectors). */
#include "maths.h"

void vec3_mul_matrix(RwV3d *out, RwMatrix *m, RwV3d *v)
{
    out->x = v->x * m->right.x + v->y * m->up.x + v->z * m->at.x + m->pos.x;
    out->y = v->x * m->right.y + v->y * m->up.y + v->z * m->at.y + m->pos.y;
    out->z = v->x * m->right.z + v->y * m->up.z + v->z * m->at.z + m->pos.z;
}

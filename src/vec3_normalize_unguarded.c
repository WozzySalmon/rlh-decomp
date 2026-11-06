/* vec3_normalize_unguarded 0x1e1ef8: scales v to length 1, with no check
 * for a zero vector. */
#include "maths.h"

void vec3_normalize_unguarded(RwV3d *v)
{
    float inv = 1.0f / vu0_sqrt(v->x * v->x + v->y * v->y + v->z * v->z);

    v->z *= inv;
    v->x *= inv;
    v->y *= inv;
}

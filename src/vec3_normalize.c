/* vec3_normalize 0x1e1e70: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Scales v to length 1 (VU0 root), returns the length; a zero vector becomes (0,1,0), length 0. */
#include "maths.h"

float vec3_normalize(RwV3d *v)
{
    float x = v->x, y = v->y, z = v->z;
    float len = vu0_sqrt(x * x + y * y + z * z);

    if (len == 0.0f) {
        v->x = 0.0f;
        v->y = 1.0f;
        v->z = 0.0f;
        return 0.0f;
    }
    v->x = x / len;
    v->y = y / len;
    v->z = z / len;
    return len;
}

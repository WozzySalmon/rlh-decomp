/* vec3_lerp 0x1b7368: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Out = a + (b - a) t, a component at a time (out may
 * be a or b). */
#include "maths.h"

void vec3_lerp(RwV3d *out, RwV3d *a, RwV3d *b, float t)
{
    out->x = a->x + (b->x - a->x) * t;
    out->y = a->y + (b->y - a->y) * t;
    out->z = a->z + (b->z - a->z) * t;
}

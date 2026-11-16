/* triangle_normal 0x1b73b8: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since x computed
 * first (decomp-permuter, 2026-11-13)).
 * The unit normal of the triangle p0 p1 p2, the
 * cross product of the edges (p1 - p0) and (p2 - p0). */
#include "path.h"
#include "maths.h"

void triangle_normal(RwV3d *out, RwV3d *p0, RwV3d *p1, RwV3d *p2)
{
    RwV3d e1, e2;

    e1.x = p1->x - p0->x;
    e1.y = p1->y - p0->y;
    e1.z = p1->z - p0->z;
    e2.x = p2->x - p0->x;
    e2.y = p2->y - p0->y;
    e2.z = p2->z - p0->z;
    out->x = e1.y * e2.z - e1.z * e2.y;
    out->y = e1.z * e2.x - e1.x * e2.z;
    out->z = e1.x * e2.y - e1.y * e2.x;
    vec3_normalize_unguarded(out);
}

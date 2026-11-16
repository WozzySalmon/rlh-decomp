/* vec3_normalize_unguarded 0x1e1ef8: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since x, y,
 * z scaled in that order (decomp-permuter, 2026-11-13)).
 * Scales v to length 1, with no check
 * for a zero vector. */
#include "maths.h"

void vec3_normalize_unguarded(RwV3d *v)
{
    float inv = 1.0f / vu0_sqrt(v->x * v->x + v->y * v->y + v->z * v->z);

    v->x *= inv;
    v->y *= inv;
    v->z *= inv;
}

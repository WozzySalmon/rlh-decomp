/* impact_spread_vectors 0x1c2fd0: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since the
 * change decomp-permuter found (2026-11-13; research/permuter/tries/impact_spread_vectors.c)).
 * Two random unit vectors a and b across `axis` (impact_random_perpendicular_pair), both scaled by the sine of
 * `degrees`. */
#include "fx.h"

void impact_spread_vectors(RwV3d *axis, RwV3d *a, RwV3d *b, float degrees)
{
    float sine;
    float scale;

    impact_random_perpendicular_pair(axis, a, b);
    /* degrees x 2048 / 360 as a table step (verified) */
    scale = sin_table[(int)(degrees * 2048.0f / 360.0f) & TURN_MASK];
    a->x *= scale;
    a->y *= scale;
    a->z *= scale;
    /* nudge: the original reads the table again here, through a second variable */
    sine = sin_table[(int)(degrees * 2048.0f / 360.0f) & TURN_MASK];
    scale = sine;
    b->x *= scale;
    b->y *= scale;
    b->z *= scale;
}

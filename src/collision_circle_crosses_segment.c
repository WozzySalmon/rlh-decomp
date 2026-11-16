/* collision_circle_crosses_segment 0x1a2df8: byte for byte the original's (match_check.py: MATCH, 2026-11-10,
 * adopted).
 * Whether the line through a and b meets the circle (x and z) about centre of the radius: the discriminant of |a +
 * t(b-a) - c|^2 = r^2, 4AC < B*B (the original returns 1 for that; verified). */
#include "collision.h"

int collision_circle_crosses_segment(RwV3d *a, RwV3d *b, RwV3d *centre, float radius)
{
    float dx = b->x - a->x;
    float dz = b->z - a->z;
    float bb = (dx * (a->x - centre->x) + dz * (a->z - centre->z));
    float c = centre->x * centre->x + centre->z * centre->z + a->x * a->x + a->z * a->z
        - 2.0f * (centre->x * a->x + centre->z * a->z) - radius * radius;

    bb = bb + bb;
    return (dx * dx + dz * dz) * 4.0f * c < bb * bb;
}

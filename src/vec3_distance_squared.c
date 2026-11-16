/* vec3_distance_squared 0x1b96a8: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Returns the squared distance between two points (verified). */
#include "camera_track.h"

float vec3_distance_squared(RwV3d *a, RwV3d *b)
{
    float dx = a->x - b->x;
    float dy = a->y - b->y;
    float dz = a->z - b->z;

    return dx * dx + dy * dy + dz * dz;
}

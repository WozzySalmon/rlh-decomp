/* segment_plane_intersect 0x1a80b8: byte for byte the original's (match_check.py: MATCH, 2026-11-16, since
 * separating the w block, the point copy and the point update with do/while (0) block boundaries (no code of their
 * own) gives the original's schedule, and its second dot product reads normal once into $f8/$f7/$f9 held across
 * the first test).
 * Where the segment start + dir * t meets the plane through plane_point with the
 * given normal; stores t in *out_t (also when it fails) and, when t is within 0..1, the point, returning 1; 0 when
 * parallel or outside (verified). */
#include "collision.h"

int segment_plane_intersect(RwV3d *start, RwV3d *dir, RwV3d *plane_point, RwV3d *normal, RwV3d *out_point, float *out_t)
{
    float denom, t;
    RwV3d w;

    denom = (normal->x * dir->x + normal->y * dir->y) + normal->z * dir->z;
    if (denom == 0.0f)
        return 0;
    /* nudge: each do/while (0) is a block boundary only, no code of its own. The original schedules
     * the w stores as one block of their own and the point's copy and update as two more. */
    do {
    w.x = plane_point->x - start->x;
    w.y = plane_point->y - start->y;
    w.z = plane_point->z - start->z;
    } while (0);
    t = ((normal->x * w.x + normal->y * w.y) + normal->z * w.z) / denom;
    *out_t = t;
    if (t < 0.0f)
        return 0;
    if (1.0f < t)
        return 0;
    do {
    *out_point = *start;
    } while (0);
    do {
    out_point->x = out_point->x + dir->x * *out_t;
    out_point->y = out_point->y + dir->y * *out_t;
    out_point->z = out_point->z + dir->z * *out_t;
    } while (0);
    return 1;
}

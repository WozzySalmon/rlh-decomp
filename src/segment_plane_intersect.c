/* segment_plane_intersect 0x1a80b8: where the segment start + dir * t meets the plane through plane_point with the
 * given normal; stores t in *out_t (also when it fails) and, when t is within 0..1, the point, returning 1; 0 when
 * parallel or outside (verified). */
#include "collision.h"

int segment_plane_intersect(RwV3d *start, RwV3d *dir, RwV3d *plane_point, RwV3d *normal, RwV3d *out_point, float *out_t)
{
    float denom, t;
    RwV3d w;

    denom = normal->x * dir->x + normal->y * dir->y + normal->z * dir->z;
    if (denom == 0.0f)
        return 0;
    w.x = plane_point->x - start->x;
    w.y = plane_point->y - start->y;
    w.z = plane_point->z - start->z;
    t = (normal->x * w.x + normal->y * w.y + normal->z * w.z) / denom;
    *out_t = t;
    if (t < 0.0f)
        return 0;
    if (1.0f < t)
        return 0;
    *out_point = *start;
    out_point->x = out_point->x + dir->x * *out_t;
    out_point->y = out_point->y + dir->y * *out_t;
    out_point->z = out_point->z + dir->z * *out_t;
    return 1;
}

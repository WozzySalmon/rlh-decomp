/* collision_line_hit_point 0x1a7d10: traces from -> to through `world` with collision_surface_hit_cb; when the nearest hit is within the line (t <= 1) stores the hit point (+0x10); returns the hit flag (+0x24) (verified). */
#include "collision.h"

int collision_line_hit_point(void *world, RwV3d *from, RwV3d *to, LineHit *hit)
{
    LineIntersection line;
    float t;

    line.type = 1;
    line.start = *from;
    line.end = *to;
    hit->t = 32768.0f;
    rw_world_line_intersect(world, &line, collision_surface_hit_cb, hit);
    t = hit->t;
    if (t <= 1.0f) {
        float u = 1.0f - t;

        hit->point.x = u * from->x + t * to->x;
        hit->point.y = u * from->y + t * to->y;
        hit->point.z = u * from->z + t * to->z;
    }
    return hit->hit;
}

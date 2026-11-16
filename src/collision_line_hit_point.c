/* collision_line_hit_point 0x1a7d10: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since the
 * hit point is built through three inlined helpers (scale, add, copy), each writing a stack RwV3d, and y/z of the
 * hit point go through a pointer).
 * Traces from -> to through `world` with collision_surface_hit_cb; when the nearest hit is within the line (t <=
 * 1) stores the hit point (+0x10); returns the hit flag (+0x24) (verified). */
#include "collision.h"

/* The original builds the hit point through three inlined vector helpers (scale, add, copy), each through a stack
 * temporary: the code has one stack RwV3d per step and reloads the last z (inferred from the matching words). */
static __inline__ void v3_scale(RwV3d *out, RwV3d *v, float k)
{
    out->x = k * v->x;
    out->y = k * v->y;
    out->z = k * v->z;
}

static __inline__ void v3_add(RwV3d *out, RwV3d *a, RwV3d *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void v3_copy(RwV3d *out, RwV3d *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

int collision_line_hit_point(void *world, RwV3d *from, RwV3d *to, LineHit *hit)
{
    LineIntersection line;
    RwV3d tmp, sum, scaled_from, scaled_to;
    float t;

    line.type = 1;
    line.start = tmp = *from;
    line.end = tmp = *to;
    hit->t = 32768.0f;
    rw_world_line_intersect(world, &line, collision_surface_hit_cb, hit);
    t = hit->t;
    if (t <= 1.0f) {
        v3_scale(&scaled_from, from, 1.0f - t);
        v3_scale(&scaled_to, to, t);
        v3_add(&sum, &scaled_from, &scaled_to);
        v3_copy(&hit->point, &sum);
    }
    return hit->hit;
}

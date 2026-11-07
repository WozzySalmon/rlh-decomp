/* collision_trace_ray_surface 0x1a7e68: a ray from `from` to `to` against
 * the loaded world sections (from `start` when it isn't -1, then 0..29)
 * and then the base world; the first hit's point, normal, fraction and
 * surface word. Matches the original byte for byte (the feasibility
 * study, 2026-11-05). */
#include "world.h"
#include "collision.h"

int collision_trace_ray_surface(RwV3d *from, RwV3d *to, RwV3d *out_point, RwV3d *out_normal,
                                float *out_t, int *out_surface, int world_only, int start)
{
    LineHit hit;
    RwV3d a, b;
    int found = 0;
    unsigned int i;

    hit.hit = 0;
    i = 0;
    if (!world_only) {
        if (start != -1) {
            i = start;
            if ((world_sections[i].flags & SECTION_DRAWN) && world_sections[i].world) {
                a.x = from->x; a.y = from->y; a.z = from->z;
                b.x = to->x; b.y = to->y; b.z = to->z;
                found = collision_line_hit_point(world_sections[i].world, &a, &b, &hit);
            }
            if (!found) i = 0;
        }
        if (!found) {
            while (!found && i < WORLD_SECTIONS) {
                if ((world_sections[i].flags & SECTION_DRAWN) && world_sections[i].world) {
                    a.x = from->x; a.y = from->y; a.z = from->z;
                    b.x = to->x; b.y = to->y; b.z = to->z;
                    found = collision_line_hit_point(world_sections[i].world, &a, &b, &hit);
                }
                if (!found) i++;
            }
        }
    }
    if (!found) {
        a.x = from->x; a.y = from->y; a.z = from->z;
        b.x = to->x; b.y = to->y; b.z = to->z;
        found = collision_line_hit_point(world_sections[WORLD_BASE].world, &a, &b, &hit);
        if (!found) return 0;
    }
    out_normal->x = hit.tri_vec.x; out_normal->y = hit.tri_vec.y; out_normal->z = hit.tri_vec.z;   /* +0x00, the triangle's first vector (inferred) */
    out_point->x = hit.point.x; out_point->y = hit.point.y; out_point->z = hit.point.z;   /* +0x10, the hit point (inferred: the old CollisionHit record had the two vectors the other way round, so its out_point/out_normal were each other's) */
    if (out_t) *out_t = hit.t;
    if (out_surface) *out_surface = hit.surface;
    return 1;
}

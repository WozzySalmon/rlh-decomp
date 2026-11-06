/* collision_trace_ray_surface 0x1a7e68: a ray from `from` to `to` against
 * the loaded world sections (from `start` when it isn't -1, then 0..29)
 * and then the base world; the first hit's point, normal, fraction and
 * surface word. Matches the original byte for byte (the feasibility
 * study, 2026-11-05). */
#include "world.h"

typedef struct CollisionHit {    /* collision_line_hit_point's result */
    RwV3d point; int pad0;       /* +0x00 */
    RwV3d normal; int pad1;      /* +0x10 */
    float t;                     /* +0x20 the hit's fraction of the ray */
    int unknown_24;              /* +0x24 open: cleared before the trace */
    int surface;                 /* +0x28 the surface word */
} CollisionHit;

int collision_line_hit_point(void *world, RwV3d *from, RwV3d *to, CollisionHit *hit);

int collision_trace_ray_surface(RwV3d *from, RwV3d *to, RwV3d *out_normal, RwV3d *out_point,
                                float *out_t, int *out_surface, int world_only, int start)
{
    CollisionHit hit;
    RwV3d a, b;
    int found = 0;
    unsigned int i;

    hit.unknown_24 = 0;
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
    out_point->x = hit.point.x; out_point->y = hit.point.y; out_point->z = hit.point.z;
    out_normal->x = hit.normal.x; out_normal->y = hit.normal.y; out_normal->z = hit.normal.z;
    if (out_t) *out_t = hit.t;
    if (out_surface) *out_surface = hit.surface;
    return 1;
}

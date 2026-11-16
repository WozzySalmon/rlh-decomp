/* lightning_segment_hit 0x1d3620: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since the
 * no-hit arm tests the ray's result and returns 0 either way (if (trace(...)) return 0; return 0;): the two arms'
 * returns are then not shared, and the hit arm's skip branch goes to its closing jump as the original's does).
 * Returns 0. Finds what a lightning segment strikes: the nearest actor on start -> end (mask 26, limit 2.0),
 * written to *hit with its point; then a ray from start to that point against the world, and if it hits, *hit is
 * cleared; with no actor, a ray start -> end fills point and normal (verified from the words; roles inferred). */
#include "lightning.h"
#include "camera_actor.h"
#include "collision.h"

int lightning_segment_hit(Actor *actor, RwV3d *start, RwV3d *end, Actor **hit, RwV3d *point, RwV3d *normal)
{
    RwV3d b, a, c;
    int surface = 0;

    *hit = actor_segment_query(2.0f, actor, start, end, point, 26);
    if (*hit) {
        a.x = start->x;
        a.y = start->y;
        a.z = start->z;
        b.x = point->x;
        b.y = point->y;
        b.z = point->z;
        c.x = point->x;
        c.y = point->y;
        c.z = point->z;
        if (collision_trace_ray_surface(&a, &c, point, normal, 0, &surface, 1, -1))
            *hit = 0;
        return 0;
    } else {
        b.x = start->x;
        b.y = start->y;
        b.z = start->z;
        a.x = end->x;
        a.y = end->y;
        a.z = end->z;
        /* The result is tested and both ways return 0: this shape (and not a bare call) keeps the reorder pass from
         * sharing the two arms' `return 0` and sending the hit arm's skip branch past its closing jump. */
        if (collision_trace_ray_surface(&b, &a, point, normal, 0, &surface, 1, -1))
            return 0;
        return 0;
    }
}

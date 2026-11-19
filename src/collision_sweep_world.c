/* collision_sweep_world 0x1a31e0: byte for byte the original's (match_check.py: MATCH, 2026-11-12, the original
 * copies *from through a 12-byte local before it reaches s.centre (a named RwV3d, declared between s and q, gives
 * that stack slot and the bigger frame), and its q fields are written from, radius, walls, best, flag).
 * Sweeps a sphere of `radius` at `from` through the collision hull with the height band y0..y1 (ordered low to
 * high) and the wall list; on a hit with fraction <= 1 writes the nearest hit's position to *out and returns 1
 * (the triangle callback 0x1a2ea8 fills the query; verified). */
#include "collision.h"

int collision_sweep_world(RwV3d *from, WallList *walls, RwV3d *out, int flag, float radius, float y0, float y1)
{
    SphereIntersection s;
    RwV3d centre;
    SweepQuery q;
    void *found;

    s.type = 3;
    centre = *from;
    s.centre = centre;
    s.radius = radius;
    if (y0 <= y1) {
        q.low = y0;
        q.high = y1;
    } else {
        q.high = y0;
        q.low = y1;
    }
    q.from.x = from->x;
    q.from.y = from->y;
    q.from.z = from->z;
    q.radius = radius;
    q.walls = walls;
    q.best = 1.0e37f;
    q.flag = flag;
    found = rw_world_line_intersect(collision_world, (LineIntersection *)&s, collision_world_triangle_walls, &q);
    if (found && q.best <= 1.0f) {
        out->x = q.hit.x;
        out->y = q.hit.y;
        out->z = q.hit.z;
        return 1;
    }
    return 0;
}

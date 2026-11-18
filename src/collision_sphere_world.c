/* collision_sphere_world 0x1a6f20: byte for byte the original's (match_check.py: MATCH, 2026-11-16, since the
 * centre and the
 * displacement each go through a 12-byte stack local).
 * Pushes a sphere of `radius` at `centre` out of the collision hull: intersects a
 * sphere of 1.5 x radius with the world, the triangle callback moving a copy of the centre (SpherePush) out of
 * what it touches; *out is the copy's displacement (verified). */
#include "collision.h"

void collision_sphere_world(RwV3d *centre, RwV3d *out, float radius)
{
    SphereIntersection s;
    RwV3d copy;
    SpherePush push;
    RwV3d moved;

    s.type = 3;
    /* The centre reaches s.centre through a 12-byte local (verified: the original's ldl/ldr copy to its stack
     * slot at sp+0x20, then again from there to s). */
    copy = *centre;
    s.centre = copy;
    s.radius = radius * 1.5f;
    push.centre.x = centre->x;
    push.centre.y = centre->y;
    push.centre.z = centre->z;
    push.radius = radius;
    rw_world_line_intersect(collision_world, (LineIntersection *)&s, collision_sphere_triangle_cb, &push);
    /* The displacement is worked out into a local and then copied member by member to *out (verified: the
     * original's second set of three swc1, to its sp+0x50 slot, after the ones to out). */
    moved.x = push.centre.x - centre->x;
    moved.y = push.centre.y - centre->y;
    moved.z = push.centre.z - centre->z;
    out->x = moved.x;
    out->y = moved.y;
    out->z = moved.z;
}

/* collision_sphere_world 0x1a6f20: pushes a sphere of `radius` at `centre` out of the collision hull: intersects a
 * sphere of 1.5 x radius with the world, the triangle callback moving a copy of the centre (SpherePush) out of
 * what it touches; *out is the copy's displacement (verified). */
#include "collision.h"

void collision_sphere_world(RwV3d *centre, RwV3d *out, float radius)
{
    SphereIntersection s;
    SpherePush push;

    s.type = 3;
    s.centre = *centre;
    s.radius = radius * 1.5f;
    push.centre.x = centre->x;
    push.centre.y = centre->y;
    push.centre.z = centre->z;
    push.radius = radius;
    rw_world_line_intersect(collision_world, (LineIntersection *)&s, collision_sphere_triangle_cb, &push);
    out->x = push.centre.x - centre->x;
    out->y = push.centre.y - centre->y;
    out->z = push.centre.z - centre->z;
}

/* collision_circle_oriented_rect_push 0x1aaaf8: collision_circle_rect_push for a rectangle turned to the axes
 * (axis_x, axis_z, unit vectors in x/z): moves the circle into the rectangle's frame (rectangle centred at 0),
 * runs the test, and turns the push direction back to world axes. Returns 1 on overlap (verified). */
#include "collision.h"

int collision_circle_oriented_rect_push(XzPoint *circle, XzPoint *rect, XzPoint *axis_x, XzPoint *axis_z, XzPoint *half, XzPoint *push, float *depth, float radius)
{
    XzPoint local, origin;
    float dx = circle->x - rect->x;
    float dz = circle->z - rect->z;
    float px, pz;

    local.x = dx * axis_x->x + dz * axis_x->z;
    local.z = dx * axis_z->x + dz * axis_z->z;
    origin.x = 0;
    origin.z = 0;
    if (collision_circle_rect_push(&local, &origin, half, radius, push, depth) != 1)
        return 0;
    px = push->x * axis_x->x + push->z * axis_z->x;
    pz = push->x * axis_x->z + push->z * axis_z->z;
    push->x = px;
    push->z = pz;
    return 1;
}

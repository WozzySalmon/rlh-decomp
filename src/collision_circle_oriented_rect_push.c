/* collision_circle_oriented_rect_push 0x1aaaf8: byte for byte the original's (match_check.py: MATCH, 2026-11-16, since the 16-aligned XzPoint locals give its frame and slots, and a $2 pin held live across the 8-byte copy gives the copy's v1 temp and the trailing addiu v0,zero,1).
 * collision_circle_rect_push for a rectangle turned to the axes
 * (axis_x, axis_z, unit vectors in x/z): moves the circle into the rectangle's frame (rectangle centred at 0),
 * runs the test, and turns the push direction back to world axes. Returns 1 on overlap (verified). */
#include "collision.h"

int collision_circle_oriented_rect_push(XzPoint *circle, XzPoint *rect, XzPoint *axis_x, XzPoint *axis_z, XzPoint *half, XzPoint *push, float *depth, float radius)
{
    /* The original keeps every one of these points in a 16-byte stack slot (its frame is 160 bytes). */
    XzPoint d __attribute__((aligned(16)));
    XzPoint local __attribute__((aligned(16)));
    XzPoint origin __attribute__((aligned(16)));
    XzPoint res __attribute__((aligned(16)));
    XzPoint t1 __attribute__((aligned(16)));
    XzPoint t2 __attribute__((aligned(16)));
    register int keep asm("$2");

    d.x = circle->x - rect->x;
    d.z = circle->z - rect->z;
    local.x = d.x * axis_x->x + d.z * axis_x->z;
    local.z = d.x * axis_z->x + d.z * axis_z->z;
    origin.x = 0;
    origin.z = 0;
    if (collision_circle_rect_push(&local, &origin, half, radius, push, depth) != 1)
        return 0;
    t1.x = push->x * axis_x->x;
    t1.z = push->x * axis_x->z;
    t2.x = push->z * axis_z->x;
    t2.z = push->z * axis_z->z;
    res.x = t1.x + t2.x;
    res.z = t1.z + t2.z;
    /* nudge: with $2 held live across the 8-byte copy, the copy's temp takes v1 as the original's, and the
     * return's addiu v0,zero,1 then lands after it. Both asm statements are empty. */
    asm volatile("" : "=r"(keep));
    *push = res;
    asm volatile("" : : "r"(keep));
    return 1;
}

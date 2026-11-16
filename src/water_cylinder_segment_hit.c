/* water_cylinder_segment_hit 0x1e2510: byte for byte the original's (match_check.py: MATCH, 2026-11-12, the miss
 * test as b2 * b2 < a4 * c, b2 before c, the direction, step and point each a stack struct, and the miss stores
 * written z, y, x; with water.h's water_no_hit_value AT_ABS).
 * The first crossing of the line from
 * `from` through `to` with the upright cylinder of radius `offset` about
 * `centre` (x and z only). The point (height by the same fraction) goes to
 * *hit; the result is 1 when the fraction is within 0..1. A line that
 * misses the cylinder puts water_no_hit_value in all of *hit and returns 0
 * (verified).
 *
 * The original's shape: the miss test is b2 * b2 < a4 * c (the subtraction
 * is only the square root's argument), b2 is computed before c (that decides
 * the order of the two adds at +0x58), the direction `d`, the step `scaled`
 * and the point `p` are each a stack struct with its fields stored, and the
 * miss stores are written z, y, x so they come out x, z, y.
 *
 * Matching also needs water_no_hit_value declared AT_ABS in include/water.h:
 * the original builds that address in v1 (lui, lwc1), where AT() leaves it
 * to the assembler's macro, whose symbol this build cannot resolve. */
#include "water.h"

int water_cylinder_segment_hit(RwV3d *from, RwV3d *to, RwV3d *centre, RwV3d *hit, float offset)
{
    RwV3d p;
    RwV3d scaled;
    RwV3d d;
    float dx, dz, ex, ez, dy;
    float c, a2, a4, b2, root, t;

    dx = to->x - from->x;
    dz = to->z - from->z;
    ex = from->x - centre->x;
    ez = from->z - centre->z;
    b2 = 2.0f * (dx * ex + dz * ez);
    c = ((centre->x * centre->x + centre->z * centre->z) + from->x * from->x) + from->z * from->z;
    c = c - 2.0f * (centre->x * from->x + centre->z * from->z);
    c = c - offset * offset;
    a2 = dx * dx + dz * dz;
    a4 = 4.0f * a2;
    if (b2 * b2 < a4 * c) {
        hit->z = water_no_hit_value;
        hit->y = water_no_hit_value;
        hit->x = water_no_hit_value;
        return 0;
    }
    root = vu0_sqrt(b2 * b2 - a4 * c);
    dy = to->y - from->y;
    t = (-b2 - root) / (2.0f * a2);
    d.x = dx;
    d.y = dy;
    d.z = dz;
    scaled.x = t * d.x;
    scaled.y = t * d.y;
    scaled.z = t * d.z;
    p.x = from->x + scaled.x;
    p.y = from->y + scaled.y;
    p.z = from->z + scaled.z;
    hit->x = p.x;
    hit->y = p.y;
    hit->z = p.z;
    if (0.0f <= t && t <= 1.0f)
        return 1;
    return 0;
}

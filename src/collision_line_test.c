/* collision_line_test 0x1a37d0: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the line
 * copies are member by member, the hit point goes through the scaled/tp/hit locals, and the hit path sits inside
 * if (best <= 1.0f) with the miss returning through the shared block after it).
 * Casts the line from -> to through the collision hull; on a hit within the line (fraction <= 1) writes the hit
 * point to *out when given and the fraction to *fraction when given, and returns 1 (verified). The hit point is
 * built through the original's three stack locals (scaled, tp, hit; verified: their slots and the words). */
#include "collision.h"

int collision_line_test(RwV3d *from, RwV3d *to, RwV3d *out, float *fraction)
{
    LineIntersection line;
    RwV3d hit;
    RwV3d scaled;
    RwV3d tp;
    float best;
    void *found;

    line.type = 1;
    line.start.x = from->x;
    line.start.y = from->y;
    line.start.z = from->z;
    line.end.x = to->x;
    line.end.y = to->y;
    line.end.z = to->z;
    best = 2.0f;
    found = rw_world_line_intersect(collision_world, &line, collision_min_hit_cb, &best);
    if (!found)
        return 0;
    if (best <= 1.0f) {
        if (out) {
            float u = 1.0f - best;

            scaled.x = u * from->x;
            scaled.y = u * from->y;
            scaled.z = u * from->z;
            tp.x = best * to->x;
            tp.y = best * to->y;
            tp.z = best * to->z;
            hit.x = scaled.x + tp.x;
            hit.y = scaled.y + tp.y;
            hit.z = scaled.z + tp.z;
            out->x = hit.x;
            out->y = hit.y;
            out->z = hit.z;
        }
        if (fraction)
            *fraction = best;
        return 1;
    }
    return 0;
}

/* actor_closest_body_points 0x194400: byte for byte the original's (match_check.py: MATCH, 2026-11-12,
 * member-by-member position copies (lwc1/swc1, not a 3-word struct copy) and a local for b's y that the two
 * comparisons reuse).
 * The nearest points of two actors' vertical body segments: `out_a` and
 * `out_b` get both positions, the lower one's height raised toward the
 * other's, within its own height (verified). */
#include "path.h"

void actor_closest_body_points(Actor *a, RwV3d *out_a, Actor *b, RwV3d *out_b)
{
    RwV3d *pa = a->attach ? actor_target_position(a->attach) : &a->pos;
    RwV3d *pb;
    float by, top;

    out_a->x = pa->x;
    out_a->y = pa->y;
    out_a->z = pa->z;
    pb = b->attach ? actor_target_position(b->attach) : &b->pos;
    out_b->x = pb->x;
    by = pb->y;
    out_b->y = by;
    out_b->z = pb->z;
    if (out_a->y < by) {
        top = out_a->y + a->height;
        if (by < top)
            out_a->y = by;
        else
            out_a->y = top;
    } else {
        top = by + b->height;
        if (out_a->y < top)
            out_b->y = out_a->y;
        else
            out_b->y = top;
    }
}

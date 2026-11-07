/* actor_closest_body_points 0x194400: the nearest points of two actors'
 * vertical body segments: `out_a` and `out_b` get both positions, the
 * lower one's height raised toward the other's, within its own height
 * (verified). */
#include "path.h"

void actor_closest_body_points(Actor *a, RwV3d *out_a, Actor *b, RwV3d *out_b)
{
    RwV3d *pa = a->attach ? actor_target_position(a->attach) : &a->pos;
    RwV3d *pb;
    float top;

    *out_a = *pa;
    pb = b->attach ? actor_target_position(b->attach) : &b->pos;
    *out_b = *pb;
    if (out_a->y < pb->y) {
        top = out_a->y + a->height;
        if (pb->y < top)
            out_a->y = pb->y;
        else
            out_a->y = top;
    } else {
        top = pb->y + b->height;
        if (out_a->y < top)
            out_b->y = out_a->y;
        else
            out_b->y = top;
    }
}

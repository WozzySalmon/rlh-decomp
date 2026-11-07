/* actor_body_point_at_height 0x194350: writes to `out` the actor's position
 * with its height replaced by the height of `point` clamped to the
 * actor's body, up from its feet by its height (used for reach tests);
 * returns `out` (verified). */
#include "path.h"

RwV3d *actor_body_point_at_height(RwV3d *out, Actor *actor, RwV3d *point)
{
    RwV3d *pos = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
    RwV3d p;
    float top;

    p = *pos;
    if (pos->y < point->y) {
        top = pos->y + actor->height;
        if (point->y < top)
            p.y = point->y;
        else
            p.y = top;
    }
    *out = p;
    return out;
}

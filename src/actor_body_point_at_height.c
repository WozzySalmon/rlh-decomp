/* actor_body_point_at_height 0x194350: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since all
 * three copies are written member by member (a struct assignment gives ldl/ldr) and pos->y is held in a local so
 * the clamp adds it again instead of reloading it).
 * Writes to `out` the actor's position
 * with its height replaced by the height of `point` clamped to the
 * actor's body, up from its feet by its height (used for reach tests);
 * returns `out` (verified).
 * The copy is member by member, not as a struct (`*out = p` would be a
 * ldl/ldr block copy), and `y` holds pos->y so the clamp reuses the
 * register instead of reloading it (verified by the match). */
#include "path.h"

RwV3d *actor_body_point_at_height(RwV3d *out, Actor *actor, RwV3d *point)
{
    RwV3d *pos = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
    RwV3d p;
    float y, top;

    p.x = pos->x;
    y = pos->y;
    p.y = y;
    p.z = pos->z;
    if (y < point->y) {
        top = y + actor->height;
        if (point->y < top)
            p.y = point->y;
        else
            p.y = top;
    }
    out->x = p.x;
    out->y = p.y;
    out->z = p.z;
    return out;
}

/* actor_set_body_position 0x194b10: byte for byte the original's (match_check.py: MATCH, 2026-12-23, since the up
 * axis is copied by an inline helper in both arms of the attach test, then scaled and added by helpers, and the
 * position after the move has its own variable).
 * Puts the actor at `to`, flags it moved, re-links its grid cell and finds the world section of its mid-height point
 * (position plus half its height along its up axis) (inferred). */
#include "path.h"

void actor_set_body_position(Actor *actor, RwV3d *to)
{
    RwV3d *pos = &actor->pos;
    RwV3d *p;
    RwV3d mid, offset;
    RwV3d axis;
    float half;
    int *d = (int *)ACTOR_DATA(actor);

    actor->pos.x = to->x;
    actor->flags |= 0x2000000;
    pos->y = to->y;
    pos->z = to->z;
    actor_grid_move(&actor_grid, actor);
    p = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
    half = actor->height * 0.5f;
    if (actor->attach)
        copy_vec3(&axis, &((RwMatrix *)path_point_position(actor->attach))->up);
    else
        copy_vec3(&axis, &actor->up);
    times_vec3_each(&offset, &axis, half);
    add_vec3(&mid, p, &offset);
    d[1] = world_section_at_fn(&mid, d[1]);
}

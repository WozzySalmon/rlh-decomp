/* actor_set_body_position 0x194b10: puts the actor at `to`, flags it moved,
 * re-links its grid cell and finds the world section of its mid-height
 * point (position plus half its height along its up axis) (inferred). */
#include "path.h"

void actor_set_body_position(Actor *actor, RwV3d *to)
{
    RwV3d *pos = &actor->pos;
    RwV3d *up;
    RwV3d mid, axis, offset;
    float half;

    actor->pos.x = to->x;
    actor->flags |= 0x2000000;
    actor->pos.y = to->y;
    actor->pos.z = to->z;
    actor_grid_move(&actor_grid, actor);
    if (actor->attach)
        pos = actor_target_position(actor->attach);
    half = actor->height * 0.5f;
    if (actor->attach)
        up = (RwV3d *)((char *)path_point_position(actor->attach) + 0x10);
    else
        up = &actor->body_pos;
    axis = *up;
    offset.x = half * axis.x;
    offset.y = half * axis.y;
    offset.z = half * axis.z;
    mid.x = pos->x + offset.x;
    mid.y = pos->y + offset.y;
    mid.z = pos->z + offset.z;
    ACTOR_SECTION(actor) = world_section_at_fn(&mid, ACTOR_SECTION(actor));
}

/* actor_set_body_position 0x194b10: UNCHECKED (match_check.py: NO MATCH, 35 words differ, ours 74 words, original
 * 77; the result pointer is copied after the attachment reload, and the axis stays in registers where the original
 * reloads it from the stack (3 words shorter)).
 * One local carries both the
 * height and the up axis's x, which puts the axis's x in the original's $f1 without a pin.
 * Puts the actor at `to`, flags it moved,
 * re-links its grid cell and finds the world section of its mid-height
 * point (position plus half its height along its up axis) (inferred). */
#include "path.h"

void actor_set_body_position(Actor *actor, RwV3d *to)
{
    RwV3d *pos = &actor->pos;
    RwV3d *up;
    RwV3d mid, offset;
    RwV3d axis;
    float half, px, py, pz;
    float hx;
    int *d = (int *)ACTOR_DATA(actor);

    actor->pos.x = to->x;
    actor->flags |= 0x2000000;
    pos->y = to->y;
    pos->z = to->z;
    actor_grid_move(&actor_grid, actor);
    if (actor->attach) {
        pos = actor_target_position(actor->attach);
    }
    hx = actor->height;
    half = hx * 0.5f;
    if (actor->attach) {
        up = (RwV3d *)((char *)path_point_position(actor->attach) + 0x10);
        hx = up->x;
    } else {
        up = &actor->up;
        hx = up->x;
    }
    axis.x = hx;
    axis.y = up->y;
    axis.z = up->z;
    offset.x = half * axis.x;
    offset.y = half * axis.y;
    offset.z = half * axis.z;
    px = pos->x;
    py = pos->y;
    pz = pos->z;
    mid.x = px + offset.x;
    mid.y = py + offset.y;
    mid.z = pz + offset.z;
    d[1] = world_section_at_fn(&mid, d[1]);
}

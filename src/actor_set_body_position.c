/* actor_set_body_position 0x194b10: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since the
 * kind's data base is read through one pointer, the position is stored through a pointer, the up axis's x is read
 * in each arm, the axis and position are copied member by member, and three compiler nudges: a $f1 pin for the
 * axis x, a memory barrier after the axis copy (the original reloads it from the stack) and one after the position
 * call (copy before the reload)).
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
    register float ax asm("$f1");   /* nudge: the original loads the up axis's x into $f1 */
    int *d = (int *)ACTOR_DATA(actor);

    actor->pos.x = to->x;
    actor->flags |= 0x2000000;
    pos->y = to->y;
    pos->z = to->z;
    actor_grid_move(&actor_grid, actor);
    if (actor->attach) {
        pos = actor_target_position(actor->attach);
        asm volatile("" ::: "memory");   /* nudge: the original copies the result before it reloads the attachment */
    }
    half = actor->height * 0.5f;
    if (actor->attach) {
        up = (RwV3d *)((char *)path_point_position(actor->attach) + 0x10);
        ax = up->x;
    } else {
        up = &actor->up;
        ax = up->x;
    }
    axis.x = ax;
    axis.y = up->y;
    axis.z = up->z;
    asm volatile("" ::: "memory");   /* nudge: the original reloads axis from the stack */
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

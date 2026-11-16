/* water_segment_test 0x1e6bc0: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since a shared
 * fail label before the body, the grid as (water_grids + i)->field, and the plane centre in a block of its own).
 * Tests the segment from -> to against a water actor (kind 0x18, not down): a cylinder (grid shape 1) by
 * water_cylinder_segment_hit, else the grid's plane by water_plane_segment_hit limited to its rectangle (the hit's
 * offset from the actor, projected on two sides, within 0..1). Writes the hit; 1 on a hit.
 *
 * The shapes the original's code fixes: its fail block sits just before the body, which the state check falls into
 * and the actor-null check branches to; `goto body` jumps over it, and the last check goes to `fail:`. With plain
 * returns throughout, the block moves to the end of the function and 95 of the 128 words differ. The grid is
 * reached as `(water_grids + i)->field` at each use, the original keeping the index and not a grid pointer; and
 * the plane path's copy of the centre uses a pointer of its own inside a block, which is what puts the centre in
 * a0 with the branch-likely. */
#include "water.h"
#include "actor_kind.h"

int water_segment_test(Actor *water, RwV3d *from, RwV3d *to, RwV3d *hit)
{
    WaterData *block;
    RwV3d *centre;
    RwV3d pos;       /* sp+0: the centre's three fields copied; the reads fold back to the pointer's loads */
    RwV3d d;         /* sp+16: the hit's offset from the centre */
    float t;
    int i;

    if (water == 0)
        return 0;
    if (water->kind != KIND_WATER)
        return 0;
    block = WATER_DATA(water);
    if (block->state == 2)
        return 0;
    goto body;
fail:
    return 0;
body:
    i = block->grid - 1;
    if ((water_grids + i)->shape == 1) {
        centre = water->attach ? actor_target_position(water->attach) : &water->pos;
        return water_cylinder_segment_hit(from, to, centre, hit, (water_grids + i)->offset);
    }
    if (!water_plane_segment_hit(from, to, &(water_grids + i)->normal, hit, (water_grids + i)->offset))
        return 0;
    {
        RwV3d *c = water->attach ? actor_target_position(water->attach) : &water->pos;

        pos.x = c->x;
        pos.y = c->y;
        pos.z = c->z;
    }
    d.x = hit->x - pos.x;
    d.y = hit->y - pos.y;
    d.z = hit->z - pos.z;
    t = segment_param(&(water_grids + i)->corner_a, &(water_grids + i)->corner_b, &d);
    if (t < 0.0f || 1.0f < t)
        return 0;
    t = segment_param(&(water_grids + i)->corner_a, &(water_grids + i)->corner_c, &d);
    if (t < 0.0f || 1.0f < t)
        goto fail;
    return 1;
}

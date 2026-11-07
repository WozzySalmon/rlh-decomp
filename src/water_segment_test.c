/* water_segment_test 0x1e6bc0: tests the segment from -> to against a water actor (kind 0x18, not down): a cylinder (grid shape 1) by water_cylinder_segment_hit, else the grid's plane by water_plane_segment_hit limited to its rectangle (the hit's offset from the actor, projected on two sides, within 0..1). Writes the hit; 1 on a hit. */
#include "water.h"

int water_segment_test(Actor *water, RwV3d *from, RwV3d *to, RwV3d *hit)
{
    WaterData *block;
    WaterGrid *grid;
    RwV3d *centre;
    RwV3d d;
    float t;

    if (water == 0)
        return 0;
    if (water->kind != KIND_WATER)
        return 0;
    block = WATER_DATA(water);
    if (block->state == 2)
        return 0;
    grid = &water_grids[block->grid - 1];
    if (grid->shape == 1) {
        centre = water->attach ? actor_target_position(water->attach) : &water->pos;
        return water_cylinder_segment_hit(from, to, centre, hit, grid->offset);
    }
    if (!water_plane_segment_hit(from, to, &grid->normal, hit, grid->offset))
        return 0;
    centre = water->attach ? actor_target_position(water->attach) : &water->pos;
    d.x = hit->x - centre->x;
    d.y = hit->y - centre->y;
    d.z = hit->z - centre->z;
    t = segment_param(&grid->corner_a, &grid->corner_b, &d);
    if (t < 0.0f)
        return 0;
    if (1.0f < t)
        return 0;
    t = segment_param(&grid->corner_a, &grid->corner_c, &d);
    if (t < 0.0f)
        return 0;
    if (1.0f < t)
        return 0;
    return 1;
}

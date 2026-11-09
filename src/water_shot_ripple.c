/* water_shot_ripple 0x1e6dc0: plays the water's hit sound and adds a ripple of the given strength to its grid at a point (given in the world, passed on relative to the actor). Nothing for a non-water or a type 0x62 (hidden) water. */
#include "water.h"

void water_shot_ripple(Actor *water, RwV3d *point, float strength)
{
    WaterData *block;
    RwV3d *centre;
    RwV3d rel;

    if (water == 0)
        return;
    if (water->kind != KIND_WATER)
        return;
    block = WATER_DATA(water);
    if (block->type == 0x62)
        return;
    centre = water->attach ? actor_target_position(water->attach) : &water->pos;
    rel.x = point->x - centre->x;
    rel.y = point->y - centre->y;
    rel.z = point->z - centre->z;
    actor_play_sound(block->hit_sound, water, 0, 0.0f, 0.0f, 0);
    water_add_ripple(block->grid, &rel, strength);
}

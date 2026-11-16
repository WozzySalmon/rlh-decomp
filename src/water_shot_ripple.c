/* water_shot_ripple 0x1e6dc0: byte for byte the original's (match_check.py: MATCH, 2026-11-12, the vector
 * difference through three block-scoped float temporaries, and the original's second water-centre evaluation
 * copied into a local nothing reads).
 * Plays the water's hit sound and adds a ripple of the given strength to its grid at a point (given in the world,
 * passed on relative to the actor). Nothing for a non-water or a type 0x62 (hidden) water. */
#include "water.h"
#include "actor_kind.h"

void water_shot_ripple(Actor *water, RwV3d *point, float strength)
{
    WaterData *block;
    RwV3d *centre;
    RwV3d *again;
    RwV3d rel;
    RwV3d at;

    if (water == 0)
        return;
    if (water->kind != KIND_WATER)
        return;
    block = WATER_DATA(water);
    if (block->type == 0x62)
        return;
    centre = water->attach ? actor_target_position(water->attach) : &water->pos;
    {
        float dx = point->x - centre->x;
        float dy = point->y - centre->y;
        float dz = point->z - centre->z;

        rel.x = dx;
        rel.y = dy;
        rel.z = dz;
    }
    /* The original works out the water's centre a second time and copies it into a
     * local nothing reads (verified: its words; the copy's words are in the output). */
    again = water->attach ? actor_target_position(water->attach) : &water->pos;
    at.x = again->x;
    at.y = again->y;
    at.z = again->z;
    actor_play_sound(block->hit_sound, water, 0, 0.0f, 0.0f, 0);
    water_add_ripple(block->grid, &rel, strength);
    (void)at;
}

/* effect_zone_test 0x17c700: whether the player is inside an effect zone: every test the zone gives must pass
 * (both flags set; the player inside its region by the region rule; within its distance), and a zone with no test
 * never passes. */
#include "effect.h"
#include "creature.h"
#include "trigger.h"

int effect_zone_test(Actor *zone, Actor *player)
{
    EffectZoneData *z = EFFECT_ZONE_DATA(zone);
    int has_flags = 0, has_region, has_distance;
    int flags_ok, region_ok, distance_ok;
    RwV3d zone_pos, player_pos, *p;
    float distance, height;

    if (z->flag_a != 255)
        has_flags = z->flag_b != 255;
    has_distance = 0.0f < z->distance;
    has_region = z->region != 0;
    if (!has_flags && !has_region && !has_distance)
        return 0;

    p = zone->attach ? actor_target_position(zone->attach) : &zone->pos;
    zone_pos.x = p->x;
    zone_pos.y = p->y;
    zone_pos.z = p->z;
    p = player->attach ? actor_target_position(player->attach) : &player->pos;
    player_pos.x = p->x;
    player_pos.y = p->y;
    player_pos.z = p->z;
    distance = vu0_distance(&zone_pos, &player_pos);

    height = player->height + player->height;
    if (1.7f < height)
        height = player->height;

    flags_ok = 0;
    if (has_flags && trigger_get(z->flag_a))
        flags_ok = trigger_get(z->flag_b) != 0;
    region_ok = 0;
    if (has_region) {
        p = player->attach ? actor_target_position(player->attach) : &player->pos;
        region_ok = region_contains_point(height, p, z->region) != 0;
    }
    distance_ok = 0;
    if (has_distance && distance <= z->distance)
        distance_ok = 1;

    if (has_flags && !flags_ok)
        return 0;
    if (has_region && !region_ok)
        return 0;
    if (has_distance && !distance_ok)
        return 0;
    return 1;
}

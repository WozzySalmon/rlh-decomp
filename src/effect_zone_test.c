/* effect_zone_test 0x17c700: byte for byte the original's (match_check.py: MATCH, 2026-11-21, in plain C: the VU0
 * distance is written out with maths.h's VU0_DISTANCE_T8 on an aligned float[8] among the locals, every write in
 * bounds; before, it wrote the second point past the end of a 16-byte block).
 * The forced match's notes: the verdict is one local
 * set to 0 before each test group and to 1 at the end, so every failure is a plain jump to the one epilogue, and
 * region_contains_point is called with the original's argument order through a cast so its a0 copy precedes the
 * height's move to f12.
 * Whether the player is inside an effect zone: every test the zone gives must
 * pass (both flags set; the player inside its region by the region rule; within its distance), and a zone with no
 * test never passes (verified).
 */
#include "effect.h"
#include "creature.h"
#include "trigger.h"


int effect_zone_test(Actor *zone, Actor *player)
{
    EffectZoneData *z = EFFECT_ZONE_DATA(zone);
    int has_region, has_distance, has_flags = 0;
    int flags_ok, distance_ok;
    int region_ok;
    RwV3d zone_pos, player_pos, *p, *q, *r;
    float t[8] __attribute__((aligned(16)));
    float distance, height;
    int ret;

    if (z->flag_a != 255)
        has_flags = z->flag_b != 255;
    has_region = z->region != 0;
    has_distance = 0.0f < z->distance;
    ret = 0;
    if (!has_flags && !has_region && !has_distance)
        goto out;
    p = zone->attach ? actor_target_position(zone->attach) : &zone->pos;
    zone_pos.x = p->x;
    zone_pos.y = p->y;
    zone_pos.z = p->z;
    q = player->attach ? actor_target_position(player->attach) : &player->pos;
    player_pos.x = q->x;
    player_pos.y = q->y;
    player_pos.z = q->z;
    VU0_DISTANCE_T8(distance, t, zone_pos, player_pos);

    height = player->height + player->height;
    if (1.7f < height)
        height = player->height;

    flags_ok = 0;
    if (has_flags && trigger_get(z->flag_a))
        flags_ok = trigger_get(z->flag_b) != 0;
    region_ok = 0;
    if (has_region) {
        r = player->attach ? actor_target_position(player->attach) : &player->pos;
        /* the original passes the point before the height, so the copy to a0 comes before the move to f12;
         * both orders send the same values to the same registers (the height is a float, so it is f12 either way) */
        region_ok = ((int (*)(RwV3d *, float, int))region_contains_point)(r, height, z->region) != 0;
    }
    distance_ok = 0;
    if (has_distance && distance <= z->distance)
        distance_ok = 1;

    ret = 0;
    if (has_flags && !flags_ok)
        goto out;
    if (has_region && !region_ok)
        goto out;
    if (has_distance && !distance_ok)
        goto out;
    ret = 1;
out:
    return ret;
}

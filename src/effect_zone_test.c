/* effect_zone_test 0x17c700: byte for byte the original's (match_check.py: MATCH, 2026-11-20, in plain C: the VU0
 * blocks are u_long128 locals filled through a float pointer, as in npc_distance_at_least, and the VU0 asm leaves
 * $2 off its clobbers).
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

/* The VU0 distance as this file inlines it (as npc_distance_at_least): the two points in two 16-byte blocks,
 * u_long128 locals (maths.h) filled through a float pointer to the first, the second point at pa[4]. GCC can't
 * fold that pointer onto sp, so the stores go through it and the caller's copies are read back from their stack
 * slots, as in the original. */
static __inline__ float effect_zone_distance(RwV3d *a, RwV3d *b)
{
    u_long128 va, vb;
    float *pa;
    float r;

    pa = (float *)&va;
    pa[0] = a->x; pa[1] = a->y; pa[2] = a->z;
    pa[4] = b->x; pa[5] = b->y; pa[6] = b->z;
    __asm__ __volatile__(
        "lqc2 $vf4, 0(%1)\n\t"
        "lqc2 $vf5, 0(%2)\n\t"
        "vsub.xyz $vf5, $vf5, $vf4\n\t"
        "vmul.xyz $vf4, $vf5, $vf5\n\t"
        "vaddy.x $vf4, $vf4, $vf4\n\t"
        "vaddz.x $vf4, $vf4, $vf4\n\t"
        "vsqrt Q, $vf4x\n\t"
        "vwaitq\n\t"
        "cfc2 $2, $vi22\n\t"
        "mtc1 $2, %0"
        : "=f"(r) : "r"(pa), "r"((float *)&vb) : "memory");
    return r;
}

int effect_zone_test(Actor *zone, Actor *player)
{
    EffectZoneData *z = EFFECT_ZONE_DATA(zone);
    int has_region, has_distance, has_flags = 0;
    int flags_ok, distance_ok;
    int region_ok;
    RwV3d zone_pos, player_pos, *p, *q, *r;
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
    distance = effect_zone_distance(&zone_pos, &player_pos);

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

/* creature_fire 0x119798: byte for byte the original's (match_check.py: MATCH, 2026-12-23, since the distance and
 * the unit vector are maths.h's inline helpers with their volatile scratch buffers, and the distance and the
 * direction are inline helpers of their own).
 * The creature's shooting step. Asks its target
 * for its centre (message 126). A type 31 holding a gun toggles the gun's
 * alternate-mode bit (mode_flags bit 31) by the distance to the target
 * against the gun's range window and ai_flags 0x2000 / 0x4000; a type 58
 * stops when its weapon answers message 73 with 0. Then, for `primary`
 * (and again for `secondary` with the second muzzle) it takes the muzzle
 * position, aims at the target's centre (VU0 unit vector) and calls
 * weapon_hitscan. */
#include "creature.h"
#include "weapon.h"
#include "maths.h"

/* The creature's and the weapon's data blocks (actor + 0x168) are read from
 * their bases, as the original does: its fields are at +0x14 (creature.h's
 * spawn_health), +0x74 (the held weapon), +0xd0 (ai_flags) and +0xe4 (link);
 * the weapon's mode_flags at +0x1c, cost at +0x28, alt_cost at +0x58 and
 * alt_field_1d0 at +0x68 (verified: the disassembly's addiu sN,actor,360). */
#define CREATURE_AT(off, type) (*(type *)(d + (off)))
#define WEAPON (*(Weapon **)(d + 0x74))
#define GUN_AT(off, type) (*(type *)(w + (off)))

static __inline__ void copy_vec3(RwV3d *dst, RwV3d *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static __inline__ void sub_vec3(RwV3d *dst, RwV3d *a, RwV3d *b)
{
    dst->x = a->x - b->x;
    dst->y = a->y - b->y;
    dst->z = a->z - b->z;
}

/* o = b - a, worked out in a vector of its own. */
static __inline__ void direction_to(RwV3d *o, RwV3d *a, RwV3d *b)
{
    RwV3d d;

    sub_vec3(&d, b, a);
    copy_vec3(o, &d);
}

/* How far the creature's centre is from the point. */
static __inline__ float distance_to_point(Creature *creature, RwV3d *point)
{
    RwV3d centre;
    RwV3d a;
    RwV3d b;

    actor_send_message((Actor *)creature, 0, MSG_AIM_POINT, (int)&centre, 0);
    copy_vec3(&a, &centre);
    copy_vec3(&b, point);
    return vec3_distance_inline(&a, &b);
}

void creature_fire(Creature *creature, int primary, int secondary)
{
    /* The frame's layout is the original's: dir 0, muzzle 16, target_centre 32, my_centre 48,
     * the distance's two copies at 64 and 80, its float[8] at 96 and the reply at 128; the
     * frame is 256 bytes (verified from the disassembly). */
    RwV3d dir __attribute__((aligned(16)));
    RwV3d muzzle __attribute__((aligned(16)));
    RwV3d target_centre __attribute__((aligned(16)));
    CreatureLink *link;
    char *d = ACTOR_DATA(creature);
    char *w;
    float dist, range;
    int set;
    int reply;

    actor_send_message(creature->target, (Actor *)creature, MSG_AIM_POINT, (int)&target_centre, 0);
    if (creature->type == 31) {
        w = ACTOR_DATA((Actor *)WEAPON);
        if ((unsigned int)CREATURE_AT(0x14, int) < GUN_AT(0x28, int) + 2)
            return;
        link = CREATURE_AT(0xe4, CreatureLink *);
        if (link->mode >= 0 && (GUN_AT(0x1c, unsigned int) & 0x10) != 0) {
            dist = distance_to_point(creature, &target_centre);
            range = creature_weapon_lob_range((Actor *)WEAPON, 1);
            set = GUN_AT(0x68, float) * 6.0f < dist && dist < range;
            if (set && (unsigned int)CREATURE_AT(0x14, int) < GUN_AT(0x58, int) + 2)
                set = 0;
            /* The original tests ai_flags 0x4000 once and shares one OR/AND pair for the rest, so the
             * cases are written as this if/else (verified: the words). */
            if (set && !(CREATURE_AT(0xd0, unsigned int) & 0x4000)) {
                GUN_AT(0x1c, unsigned int) |= 0x80000000;
            } else {
                if (set)          /* ai_flags 0x4000 blocked the direct set: the shared pair clears it */
                    set = 0;
                else if (CREATURE_AT(0xd0, unsigned int) & 0x2000)
                    set = 1;
                if (set)
                    GUN_AT(0x1c, unsigned int) |= 0x80000000;
                else
                    GUN_AT(0x1c, unsigned int) &= 0x7fffffff;
            }
        } else {
            GUN_AT(0x1c, unsigned int) &= 0x7fffffff;
        }
    } else if (creature->type == 58) {
        if (WEAPON) {
            /* the original reads the answer into v0 */
            int r;
            actor_send_message((Actor *)WEAPON, (Actor *)creature, 73, (int)&reply, 0);
            r = reply;
            if (r == 0)
                return;
        }
    }
    if (primary && WEAPON) {
        if (creature_muzzle_position(creature, 0, &muzzle)) {
            direction_to(&dir, &muzzle, &target_centre);
            vec3_normalize_inline(&dir);
            weapon_hitscan(WEAPON, &muzzle, &dir, creature->target, 0);
        }
    }
    if (secondary && WEAPON) {
        if (creature_muzzle_position(creature, 1, &muzzle)) {
            direction_to(&dir, &muzzle, &target_centre);
            vec3_normalize_inline(&dir);
            weapon_hitscan(WEAPON, &muzzle, &dir, creature->target, 0);
        }
    }
}

/* weapon_world_impact 0x1468a8: byte for byte the original's (match_check.py: MATCH, 2026-12-23, since the facing
 * vector is copied whole by an inline helper in both arms of the attach test (GCC merges the y and z tails, and x
 * lands in $f1)).
 * A shot hits the world at `position` with surface `normal`. Unless hit_kind is 9 it leaves a decal (dark, or pale
 * and twice the size for kind 3; none for kind 4) with 40 sparks, then 3 sparks thrown along the holder's forward;
 * hit_kind 9 leaves a decal of two fixed colours instead. Then plays one of three hit sounds there (the alternate
 * when mode_flags is negative and it is set). */
#include "decal.h"
#include "attach.h"
#include "weapon.h"
#include "fx.h"
#include "rand.h"



/* The weapon's data block from +0x168 (the original builds this base once);
 * offsets relative to the block, the Weapon offset in the comment. */
typedef struct WeaponImpactBlock {
    int model;                   /* +0x00 as weapon.h's Weapon at this offset (verified: offsets) */
    int section;                 /* +0x04 as weapon.h's Weapon at this offset (verified: offsets) */
    char unknown_08[0x0c];       /* +0x08 nothing uses it by name; its meaning is open */
    int stack_count;             /* +0x14 as weapon.h's Weapon at this offset (verified: offsets) */
    float pickup_size;           /* +0x18 as weapon.h's Weapon at this offset (verified: offsets) */
    unsigned int mode_flags;     /* +0x1c = Weapon.mode_flags */
    unsigned int tint;           /* +0x20 as weapon.h's Weapon at this offset (verified: offsets) */
    int ammo;                    /* +0x24 as weapon.h's Weapon at this offset (verified: offsets) */
    int cost;                    /* +0x28 as weapon.h's Weapon at this offset (verified: offsets) */
    int damage;                  /* +0x2c as weapon.h's Weapon at this offset (verified: offsets) */
    int hit_kind;                /* +0x30 = Weapon.hit_kind */
    float lock_range;            /* +0x34 as weapon.h's Weapon at this offset (verified: offsets) */
    float inner_radius;          /* +0x38 as weapon.h's Weapon at this offset (verified: offsets) */
    float falloff;               /* +0x3c as weapon.h's Weapon at this offset (verified: offsets) */
    float fire_rate;             /* +0x40 as weapon.h's Weapon at this offset (verified: offsets) */
    int capacity;                /* +0x44 as weapon.h's Weapon at this offset (verified: offsets) */
    int burst_limit;             /* +0x48 as weapon.h's Weapon at this offset (verified: offsets) */
    float fire_range;            /* +0x4c as weapon.h's Weapon at this offset (verified: offsets) */
    int projectile_type;         /* +0x50 the projectile type handed to ammo_create, 0 none; 0x71 also picks shell
                                  * model 0x77 (verified: weapon_spawn_projectile, weapon_eject_shell) */
    char unknown_54[0x04];       /* +0x54 nothing uses it by name; its meaning is open */
    int alt_cost;                /* +0x58 as weapon.h's Weapon at this offset (verified: offsets) */
    int alt_damage;              /* +0x5c as weapon.h's Weapon at this offset (verified: offsets) */
    int alt_hit_kind;            /* +0x60 as weapon.h's Weapon at this offset (verified: offsets) */
    float alt_lock_range;        /* +0x64 as weapon.h's Weapon at this offset (verified: offsets) */
    float alt_inner_radius;         /* +0x68 as weapon.h's Weapon at this offset (verified: offsets) */
    float alt_falloff;         /* +0x6c as weapon.h's Weapon at this offset (verified: offsets) */
    float alt_fire_rate;         /* +0x70 as weapon.h's Weapon at this offset (verified: offsets) */
    char unknown_74[0x04];       /* +0x74 nothing uses it by name; its meaning is open */
    int alt_burst_limit;         /* +0x78 as weapon.h's Weapon at this offset (verified: offsets) */
    float alt_fire_range;        /* +0x7c as weapon.h's Weapon at this offset (verified: offsets) */
    int alt_projectile_type;     /* +0x80 the alternate fire's projectile type handed to ammo_create, 0 none; 0x71 also
                                  * picks shell model 0x77 (verified: weapon_spawn_projectile, weapon_eject_shell) */
    char unknown_84[0x04];       /* +0x84 nothing uses it by name; its meaning is open */
    float knockback;             /* +0x88 as weapon.h's Weapon at this offset (verified: offsets) */
    int max_damage;              /* +0x8c as weapon.h's Weapon at this offset (verified: offsets) */
    int max_capacity;            /* +0x90 as weapon.h's Weapon at this offset (verified: offsets) */
    int max_burst_limit;         /* +0x94 as weapon.h's Weapon at this offset (verified: offsets) */
    int fire_effect;             /* +0x98 as weapon.h's Weapon at this offset (verified: offsets) */
    int alt_fire_effect;         /* +0x9c as weapon.h's Weapon at this offset (verified: offsets) */
    int fire_sound;              /* +0xa0 as weapon.h's Weapon at this offset (verified: offsets) */
    int alt_fire_sound;          /* +0xa4 as weapon.h's Weapon at this offset (verified: offsets) */
    int reload_sound;            /* +0xa8 as weapon.h's Weapon at this offset (verified: offsets) */
    int hit_sound;               /* +0xac = Weapon.hit_sound */
    int alt_hit_sound;           /* +0xb0 = Weapon.alt_hit_sound */
} WeaponImpactBlock;

static __inline__ void copy_vec3(RwV3d *dst, RwV3d *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

void weapon_world_impact(Weapon *weapon, RwV3d *position, RwV3d *normal, int kind)
{
    Actor *actor = &weapon->actor;
    WeaponImpactBlock *d = (WeaponImpactBlock *)ACTOR_DATA(actor);
    unsigned char colour[4];
    RwV3d direction;
    unsigned char colour2[4];
    float size;
    int sound;

    if (d->hit_kind != 9) {
        if (kind != 4) {
            int colour_size = 4;
            memset(colour, 0, colour_size);
            colour[3] = 255;
            size = (rand_bell() * 0.5f + 1.0f) * 0.02500000037252903f;
            if (kind == 3) {
                size += size;
                colour[3] = 0x40;
                colour[0] = 255;
                colour[1] = 255;
                colour[2] = 255;
            }
            decal_add(position, (d->mode_flags & 0x100) ? 6 : 10, normal, colour, size, 0);
            impact_sparks(position, 6, 0.5f, 0x28, 0.9810000658035278f, colour, 0, 0, 1);
        }
        if (actor->attach)
            copy_vec3(&direction, &((RwMatrix *)path_point_position(actor->attach))->at);
        else
            copy_vec3(&direction, &actor->forward);
        impact_sparks(position, 3, 2.0f, 8, 4.90500020980835f, 0, normal, &direction, 0);
    } else {
        memcpy(colour, impact_colour_a, 4);
        memcpy(colour2, impact_colour_b, 4);
        if (kind == 3) {
            colour[1] = 255;
            colour[2] = 255;
        }
        decal_add(position, 6, normal, colour, 0.10000000149011612f, colour2);
    }
    if ((int)d->mode_flags >= 0 || !(sound = d->alt_hit_sound))
        sound = d->hit_sound;
    weapon_play_impact(position, sound);
}

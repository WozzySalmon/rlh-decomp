/* weapon_fire_feedback 0x1456c8: byte for byte the original's (match_check.py: MATCH, 2026-11-14, the data block
 * base at actor +0x168 gives the block-relative offsets and the kind is reloaded at each test, the four rumble
 * globals are OWN, and the strength caps are conditional expressions (bc1f with both arms' moves) where the
 * duration caps are plain ifs (bc1tl)).
 * Marks the weapon as having fired
 * (mode_flags bit 0x40000000), plays its fire sound (the alternate one
 * when `alt`) unless it is type 0x129, and, when `rumble`, shakes the pad:
 * fixed strengths for the types 0x11f-0x122 and 0x124, else a strength
 * from the shot's damage plus a random -20..20, capped to 0..255, with a
 * duration from the damage too; doubled for the types 0x12c-0x12d. */
#include "weapon.h"
#include "rand.h"

/* The weapon's data block at actor +0x168, the words this function reads
 * (offsets from the block; the Weapon member's offset in the comment). */
typedef struct WeaponFeedbackData {
    int model;                   /* +0x00 as weapon.h's Weapon at this offset (verified: offsets) */
    int section;                 /* +0x04 as weapon.h's Weapon at this offset (verified: offsets) */
    char unknown_08[0x04];       /* +0x08 nothing uses it by name; its meaning is open */
    int kind;                    /* +0x0c kind (+0x174) */
    char unknown_10[0x04];       /* +0x10 nothing uses it by name; its meaning is open */
    int stack_count;             /* +0x14 as weapon.h's Weapon at this offset (verified: offsets) */
    float pickup_size;           /* +0x18 as weapon.h's Weapon at this offset (verified: offsets) */
    unsigned int mode_flags;     /* +0x1c mode_flags (+0x184) */
    unsigned int tint;           /* +0x20 as weapon.h's Weapon at this offset (verified: offsets) */
    int ammo;                    /* +0x24 as weapon.h's Weapon at this offset (verified: offsets) */
    int cost;                    /* +0x28 as weapon.h's Weapon at this offset (verified: offsets) */
    int damage;                  /* +0x2c damage (+0x194) */
    int hit_kind;                /* +0x30 as weapon.h's Weapon at this offset (verified: offsets) */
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
    int alt_damage;              /* +0x5c alt_damage (+0x1c4) */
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
    int fire_sound;              /* +0xa0 fire_sound (+0x208) */
    int alt_fire_sound;          /* +0xa4 alt_fire_sound (+0x20c) */
} WeaponFeedbackData;

OWN(0x40f86c, float rumble_strength_scale);
OWN(0x40f870, float rumble_duration_base);
OWN(0x40f874, float rumble_duration_cap);
OWN(0x40f878, float rumble_duration_scale);

void weapon_fire_feedback(Weapon *weapon, int rumble, int alt)
{
    Actor *actor = &weapon->actor;
    WeaponFeedbackData *d = (WeaponFeedbackData *)ACTOR_DATA(actor);
    float base, strength, duration, limit;

    if (!(d->mode_flags & 0x40000000))
        d->mode_flags |= 0x40000000;
    if (d->kind != 0x129) {
        if (!alt)
            actor_play_sound(d->fire_sound, actor, 0, 0.0f, 0.0f, 0);
        else
            actor_play_sound(d->alt_fire_sound, actor, 0, 0.0f, 0.0f, 0);
    }
    if (!rumble)
        return;
    if (d->kind == 0x11f) {
        rumble_large(0, 200, 0.05999999865889549f, 0.0f);
        return;
    }
    if ((unsigned int)(d->kind - 0x120) < 2) {
        rumble_large(0, 255, 0.05999999865889549f, 0.0f);
        return;
    }
    if (d->kind == 0x122) {
        rumble_large(0, 0x87, 0.23999999463558197f, 3.0f);
        return;
    }
    if (d->kind == 0x124) {
        if (!alt)
            rumble_large(0, 255, 0.11999999731779099f, 0.0f);
        else
            rumble_large(0, 255, 0.23999999463558197f, 0.0f);
        return;
    }
    if (!alt)
        base = (float)d->damage;
    else
        base = (float)d->alt_damage;
    strength = base * rumble_strength_scale + (float)rand_int_range(-20, 20);
    strength = (255.0f < strength) ? 255.0f : strength;
    strength = (strength < 0.0f) ? 0.0f : strength;
    limit = rumble_duration_cap + rumble_duration_base;
    duration = base * rumble_duration_scale * rumble_duration_cap + rumble_duration_base;
    if (limit < duration)
        duration = limit;
    if (duration < 0.0f)
        duration = 0.0f;
    if ((unsigned int)(d->kind - 0x12c) < 2) {
        strength += strength;
        duration += duration;
    }
    rumble_large(0, (int)strength, duration, 0.0f);
}

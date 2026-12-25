/* weapon_lock_reticle 0x1480b8: byte for byte the original's (match_check.py: MATCH, 2026-11-12, the data block is
 * read through ACTOR_DATA, the three globals are OWN, the vector copy is per field, and the lock counter is read a
 * second time for reticle_tick).
 * A weapon with mode_flags bit 0x10000 and a
 * lock target shows its lock reticle. The timer (+0x25c) restarts at the
 * lock duration (+0x228) when the weapon or target differs from the last
 * call's, or the last call was 2 or more updates ago; otherwise it counts
 * down by 1/30. Asks the target (message 0x7e) for the reticle position
 * and hands it to hud_reticle_set with the closed fraction 1 - timer /
 * duration. */
#include "weapon.h"
#include "screen.h"

#define TICK 0.03333333507180214f   /* 1/30 */

/* The weapon's data block at actor +0x168, the words this function reads
 * (offsets from the block; the Weapon member and the actor-relative offset in
 * the comment). */
typedef struct WeaponLockData {
    int model;                   /* +0x00 as weapon.h's Weapon at this offset (verified: offsets) */
    int section;                 /* +0x04 as weapon.h's Weapon at this offset (verified: offsets) */
    char unknown_08[0x0c];       /* +0x08 nothing uses it by name; its meaning is open */
    int stack_count;             /* +0x14 as weapon.h's Weapon at this offset (verified: offsets) */
    float pickup_size;           /* +0x18 as weapon.h's Weapon at this offset (verified: offsets) */
    unsigned int mode_flags;     /* +0x1c mode_flags (+0x184) */
    unsigned int tint;           /* +0x20 as weapon.h's Weapon at this offset (verified: offsets) */
    int ammo;                    /* +0x24 as weapon.h's Weapon at this offset (verified: offsets) */
    int cost;                    /* +0x28 as weapon.h's Weapon at this offset (verified: offsets) */
    int damage;                  /* +0x2c as weapon.h's Weapon at this offset (verified: offsets) */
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
    int hit_sound;               /* +0xac as weapon.h's Weapon at this offset (verified: offsets) */
    int alt_hit_sound;           /* +0xb0 as weapon.h's Weapon at this offset (verified: offsets) */
    int creature_hit_sound;      /* +0xb4 as weapon.h's Weapon at this offset (verified: offsets) */
    int alt_creature_hit_sound;  /* +0xb8 as weapon.h's Weapon at this offset (verified: offsets) */
    int recharge_rate;           /* +0xbc as weapon.h's Weapon at this offset (verified: offsets) */
    float lock_duration;         /* +0xc0 lock_duration (+0x228) */
    char unknown_c4[0x04];       /* +0xc4 nothing uses it by name; its meaning is open */
    float wait;                  /* +0xc8 as weapon.h's Weapon at this offset (verified: offsets) */
    float alt_wait;              /* +0xcc as weapon.h's Weapon at this offset (verified: offsets) */
    int burst_shots;             /* +0xd0 as weapon.h's Weapon at this offset (verified: offsets) */
    int alt_counter;             /* +0xd4 as weapon.h's Weapon at this offset (verified: offsets) */
    Actor *effect_actor;         /* +0xd8 as weapon.h's Weapon at this offset (verified: offsets) */
    float effect_timer;          /* +0xdc as weapon.h's Weapon at this offset (verified: offsets) */
    int effect_handle;           /* +0xe0 as weapon.h's Weapon at this offset (verified: offsets) */
    char unknown_e4[0x04];       /* +0xe4 nothing uses it by name; its meaning is open */
    int beam;                    /* +0xe8 as weapon.h's Weapon at this offset (verified: offsets) */
    int shots_fired;             /* +0xec as weapon.h's Weapon at this offset (verified: offsets) */
    Actor *last_hit;             /* +0xf0 as weapon.h's Weapon at this offset (verified: offsets) */
    float lock_timer;            /* +0xf4 lock_timer (+0x25c) */
} WeaponLockData;

OWN(0x40f8a4, Actor *reticle_target);   /* weapon.h names it; the original reaches it gp-relative */
OWN(0x40f8a8, Weapon *reticle_weapon);
OWN(0x40f8ac, unsigned int reticle_tick);

void weapon_lock_reticle(Weapon *weapon)
{
    WeaponLockData *d = (WeaponLockData *)ACTOR_DATA(weapon);
    RwV3d position, copy;
    Actor *target;

    if (!(d->mode_flags & 0x10000))
        return;
    target = weapon->lock_target;
    if (!target)
        return;
    if (weapon != reticle_weapon || target != reticle_target || update_counter - reticle_tick >= 2) {
        reticle_weapon = weapon;
        d->lock_timer = d->lock_duration;
        reticle_target = target;
    } else if (0.0f < d->lock_timer) {
        d->lock_timer = d->lock_timer - TICK;
    } else {
        d->lock_timer = 0.0f;
    }
    reticle_tick = update_counter;   /* a second read: the original loads the counter twice (verified) */
    actor_send_message(reticle_target, reticle_target, MSG_AIM_POINT, (int)&position, 0);
    copy.x = position.x;
    copy.y = position.y;
    copy.z = position.z;
    hud_reticle_set(1.0f - d->lock_timer / d->lock_duration, 1.0f, &copy);
}

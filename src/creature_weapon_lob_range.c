/* creature_weapon_lob_range 0x14fad0: byte for byte the original's (match_check.py: MATCH, 2026-11-12, the
 * weapon's data block at +0x168 is one base, the two mode-flag tests are one || with a shared lobs = 1, and both
 * lock-range returns test the slot for zero).
 * How far a creature's shot (slot 0 primary, else alternate)
 * reaches. A weapon that does not lob it fires with (mode_flags 0x20 for the primary, 0x40 for the
 * alternate) gives its lock range; one that lobs has its projectile type's defaults made
 * (ammo_defaults on a scratch record of the shell kind), and if that projectile is lobbed (flag 1)
 * the range is speed^2 x sin(2 x angle) / 9.8, else the lock range (verified). */
#include "ammo.h"
#include "creature.h"
#include "maths.h"
#include "weapon.h"

/* The weapon's data block at actor +0x168, the fields this function reads
 * (offsets from the block; the Weapon field and its actor-relative offset in
 * the comment). */
typedef struct WeaponLobData {
    int model;                   /* +0x00 (+0x168) Weapon.model */
    char unknown_04[0x08];       /* +0x04 not read here */
    int kind;                    /* +0x0c (+0x174) Weapon.kind */
    char unknown_10[0x04];       /* +0x10 not read here */
    int stack_count;             /* +0x14 (+0x17c) Weapon.stack_count */
    float pickup_size;           /* +0x18 (+0x180) Weapon.pickup_size */
    unsigned int mode_flags;     /* +0x1c mode_flags (+0x184) */
    unsigned int tint;           /* +0x20 (+0x188) Weapon.tint */
    int ammo;                    /* +0x24 (+0x18c) Weapon.ammo */
    int cost;                    /* +0x28 (+0x190) Weapon.cost */
    int damage;                  /* +0x2c (+0x194) Weapon.damage */
    int hit_kind;                /* +0x30 (+0x198) Weapon.hit_kind */
    float lock_range;            /* +0x34 lock_range (+0x19c) */
    float blast_radius;          /* +0x38 (+0x1a0) Weapon.inner_radius */
    float blast_falloff;         /* +0x3c (+0x1a4) Weapon.falloff */
    float fire_rate;             /* +0x40 (+0x1a8) Weapon.fire_rate */
    int capacity;                /* +0x44 (+0x1ac) Weapon.capacity */
    int burst_limit;             /* +0x48 (+0x1b0) Weapon.burst_limit */
    float fire_range;            /* +0x4c (+0x1b4) Weapon.fire_range */
    int projectile_type;         /* +0x50 the projectile type handed to ammo_create, 0 none; 0x71 also picks shell
                                  * model 0x77 (verified: weapon_spawn_projectile, weapon_eject_shell) */
    char unknown_54[0x04];       /* +0x54 not read here */
    int alt_cost;                /* +0x58 (+0x1c0) Weapon.alt_cost */
    int alt_damage;              /* +0x5c (+0x1c4) Weapon.alt_damage */
    int alt_hit_kind;            /* +0x60 (+0x1c8) Weapon.alt_hit_kind */
    float alt_lock_range;        /* +0x64 alt_lock_range (+0x1cc) */
    float alt_blast_radius;      /* +0x68 (+0x1d0) Weapon.alt_inner_radius */
    float alt_blast_falloff;     /* +0x6c (+0x1d4) Weapon.alt_falloff */
    float alt_fire_rate;         /* +0x70 (+0x1d8) Weapon.alt_fire_rate */
    char unknown_74[0x04];       /* +0x74 not read here */
    int alt_burst_limit;         /* +0x78 (+0x1e0) Weapon.alt_burst_limit */
    float alt_fire_range;        /* +0x7c (+0x1e4) Weapon.alt_fire_range */
    int alt_projectile_type;     /* +0x80 the alternate fire's projectile type handed to ammo_create, 0 none; 0x71 also
                                  * picks shell model 0x77 (verified: weapon_spawn_projectile, weapon_eject_shell) */
} WeaponLobData;

float creature_weapon_lob_range(Actor *actor, int slot)
{
    WeaponLobData *d = (WeaponLobData *)ACTOR_DATA(actor);
    AmmoRecord record;
    int lobs = 0;
    int idx;

    if ((slot == 0 && (d->mode_flags & 0x20)) || (slot != 0 && (d->mode_flags & 0x40)))
        lobs = 1;
    if (!lobs)
        return slot != 0 ? d->alt_lock_range : d->lock_range;
    record.type = slot == 0 ? d->projectile_type : d->alt_projectile_type;
    ammo_defaults(&record);
    if ((record.flags ^ 1) & 1)
        return slot != 0 ? d->alt_lock_range : d->lock_range;
    idx = (int)((record.lob_angle + record.lob_angle) * 2048.0f / 360.0f) & 0x7ff;
    return sin_table[idx] * (record.speed * record.speed) / 9.8f;
}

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
    char unknown_00[0x1c];
    unsigned int mode_flags;     /* +0x1c mode_flags (+0x184) */
    char unknown_20[0x34 - 0x20];
    float lock_range;            /* +0x34 lock_range (+0x19c) */
    char unknown_38[0x50 - 0x38];
    int shell_kind;              /* +0x50 shell_kind (+0x1b8) */
    char unknown_54[0x64 - 0x54];
    float alt_lock_range;        /* +0x64 alt_lock_range (+0x1cc) */
    char unknown_68[0x80 - 0x68];
    int shell_kind_alt;          /* +0x80 shell_kind_alt (+0x1e8) */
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
    record.type = slot == 0 ? d->shell_kind : d->shell_kind_alt;
    ammo_defaults(&record);
    if ((record.flags ^ 1) & 1)
        return slot != 0 ? d->alt_lock_range : d->lock_range;
    idx = (int)((record.f4c + record.f4c) * 2048.0f / 360.0f) & 0x7ff;
    return sin_table[idx] * (record.speed * record.speed) / 9.8f;
}

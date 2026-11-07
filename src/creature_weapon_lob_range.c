/* creature_weapon_lob_range 0x14fad0: how far a creature's shot (slot 0 primary, else alternate)
 * reaches. A weapon that does not lob it fires with (mode_flags 0x20 for the primary, 0x40 for the
 * alternate) gives its lock range; one that lobs has its projectile type's defaults made
 * (ammo_defaults on a scratch record of the shell kind), and if that projectile is lobbed (flag 1)
 * the range is speed^2 x sin(2 x angle) / 9.8, else the lock range (verified). */
#include "ammo.h"
#include "creature.h"
#include "maths.h"
#include "weapon.h"

float creature_weapon_lob_range(Actor *actor, int slot)
{
    Weapon *weapon = (Weapon *)actor;
    AmmoRecord record;
    int lobs = slot == 0 ? (weapon->mode_flags & 0x20) != 0 : (weapon->mode_flags & 0x40) != 0;
    int idx;

    if (!lobs)
        return slot == 0 ? weapon->lock_range : weapon->alt_lock_range;
    record.type = slot == 0 ? weapon->shell_kind : weapon->shell_kind_alt;
    ammo_defaults(&record);
    if (!((record.flags ^ 1) & 1)) {
        idx = (int)((record.f4c + record.f4c) * 2048.0f / 360.0f) & 0x7ff;
        return sin_table[idx] * (record.speed * record.speed) / 9.8f;
    }
    return slot != 0 ? weapon->alt_lock_range : weapon->lock_range;
}

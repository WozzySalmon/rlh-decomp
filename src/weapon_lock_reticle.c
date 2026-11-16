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
    char unknown_00[0x1c];
    unsigned int mode_flags;     /* +0x1c mode_flags (+0x184) */
    char unknown_20[0xc0 - 0x20];
    float lock_duration;         /* +0xc0 lock_duration (+0x228) */
    char unknown_c4[0xf4 - 0xc4];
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

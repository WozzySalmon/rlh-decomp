/* weapon_lock_reticle 0x1480b8: a weapon with mode_flags bit 0x10000 and a
 * lock target shows its lock reticle. The timer (+0x25c) restarts at the
 * lock duration (+0x228) when the weapon or target differs from the last
 * call's, or the last call was 2 or more updates ago; otherwise it counts
 * down by 1/30. Asks the target (message 0x7e) for the reticle position
 * and hands it to hud_reticle_set with the closed fraction 1 - timer /
 * duration. */
#include "weapon.h"
#include "screen.h"

#define TICK 0.03333333507180214f   /* 1/30 */

void weapon_lock_reticle(Weapon *weapon)
{
    RwV3d position, copy;
    Actor *target;
    unsigned int now;

    if (!(weapon->mode_flags & 0x10000))
        return;
    target = weapon->lock_target;
    if (!target)
        return;
    now = update_counter;
    if (reticle_weapon != weapon || target != reticle_target || now - reticle_tick >= 2) {
        reticle_weapon = weapon;
        weapon->lock_timer = weapon->lock_duration;
        reticle_target = target;
    } else if (0.0f < weapon->lock_timer) {
        weapon->lock_timer = weapon->lock_timer - TICK;
    } else {
        weapon->lock_timer = 0.0f;
    }
    reticle_tick = now;
    actor_send_message(reticle_target, reticle_target, 0x7e, (int)&position, 0);
    copy = position;
    hud_reticle_set(1.0f - weapon->lock_timer / weapon->lock_duration, 1.0f, &copy);
}

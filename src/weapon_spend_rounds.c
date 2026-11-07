/* weapon_spend_rounds 0x148408: a shot spends its rounds. Mode_flags bit
 * 0x4000: the rounds come from the holder's reserve (message 10 with the
 * cost); else the loaded count (+0x18c) drops by the cost (+0x190, or the
 * alternate's +0x1c0 when mode_flags is negative). Then, if the shot's
 * rate is above 1e-6, the wait before the next shot is set to 1 / rate:
 * +0x230 from +0x1a8 (primary), or when negative +0x230 / +0x234 from
 * +0x1d8 (bit 0x20000 picks +0x230). */
#include "weapon.h"

void weapon_spend_rounds(Weapon *weapon)
{
    Actor *actor = &weapon->actor;
    unsigned int flags = weapon->mode_flags;
    int message[3];

    if (flags & 0x4000) {
        void *attach = actor->attach;
        if (!attach)
            return;
        message[0] = ((int)flags >= 0) ? weapon->cost : weapon->alt_cost;
        message[1] = 0;
        message[2] = 0;
        actor_send_message(*(Actor **)((char *)attach + 0x10), actor, 10, (int)message, 0);
        flags = weapon->mode_flags;
    } else {
        weapon->ammo = weapon->ammo - (((int)flags >= 0) ? weapon->cost : weapon->alt_cost);
    }

    if ((int)flags >= 0) {
        if (weapon->fire_rate > 1e-6)
            weapon->wait = 1.0f / weapon->fire_rate;
    } else {
        if (weapon->alt_fire_rate > 1e-6) {
            if (flags & 0x20000)
                weapon->wait = 1.0f / weapon->alt_fire_rate;
            else
                weapon->alt_wait = 1.0f / weapon->alt_fire_rate;
        }
    }
}

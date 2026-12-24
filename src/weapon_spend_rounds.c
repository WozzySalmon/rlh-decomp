/* weapon_spend_rounds 0x148408: byte for byte the original's (match_check.py: MATCH, 2026-12-24, since it reads its
 * fields through one data-block pointer and takes the cost off in an if / else).
 * A shot spends its rounds. Mode_flags bit 0x4000: the rounds come from the holder's reserve (message 10 with the
 * cost); else the loaded count (+0x18c) drops by the cost (+0x190, or the alternate's +0x1c0 when mode_flags is
 * negative). Then, if the shot's rate is above 1e-6, the wait before the next shot is set to 1 / rate: +0x230 from
 * +0x1a8 (primary), or when negative +0x230 / +0x234 from +0x1d8 (bit 0x20000 picks +0x230).  The original reaches
 * the weapon's own words through a base at actor +0x168 (a1 copied from a0, s0 = a1 + 360), reads actor->attach
 * twice (the second read is a copy) and reloads mode_flags on both arms: the else arm's reload is dead and CSE drops
 * it, which is what keeps the reloaded value in s1 with no join copy. */
#include "weapon.h"
#include "attach.h"

void weapon_spend_rounds(Weapon *weapon)
{
    char *d = ACTOR_DATA(weapon);

    if (DATA_OWNER(Weapon, d)->mode_flags & 0x4000) {
        int message[3];

        if (weapon->actor.attach == 0)
            return;
        message[0] = (int)DATA_OWNER(Weapon, d)->mode_flags < 0 ? DATA_OWNER(Weapon, d)->alt_cost : DATA_OWNER(Weapon, d)->cost;
        message[1] = 0;
        message[2] = 0;
        if (weapon->actor.attach)
            actor_send_message(((Attach *)weapon->actor.attach)->parent, &weapon->actor, MSG_HIT, (int)message, 0);
    } else {
        if ((int)DATA_OWNER(Weapon, d)->mode_flags < 0)
            DATA_OWNER(Weapon, d)->ammo -= DATA_OWNER(Weapon, d)->alt_cost;
        else
            DATA_OWNER(Weapon, d)->ammo -= DATA_OWNER(Weapon, d)->cost;
    }
    if ((int)DATA_OWNER(Weapon, d)->mode_flags >= 0) {
        if (DATA_OWNER(Weapon, d)->fire_rate > 1e-6)
            DATA_OWNER(Weapon, d)->wait = 1.0f / DATA_OWNER(Weapon, d)->fire_rate;
    } else if (DATA_OWNER(Weapon, d)->alt_fire_rate > 1e-6) {
        if (DATA_OWNER(Weapon, d)->mode_flags & 0x20000)
            DATA_OWNER(Weapon, d)->wait = 1.0f / DATA_OWNER(Weapon, d)->alt_fire_rate;
        else
            DATA_OWNER(Weapon, d)->alt_wait = 1.0f / DATA_OWNER(Weapon, d)->alt_fire_rate;
    }
}

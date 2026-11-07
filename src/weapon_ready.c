/* weapon_ready 0x145af0: 1 when the weapon's wait is over: the alternate
 * fire's (+0x234) when mode_flags has bit 0x80000000 and not bit 0x20000,
 * else the normal one (+0x230). */
#include "weapon.h"

int weapon_ready(Weapon *weapon)
{
    float wait;

    if ((weapon->mode_flags & 0x80020000) == 0x80000000)
        wait = weapon->alt_wait;
    else
        wait = weapon->wait;
    return wait <= 0.0f;
}

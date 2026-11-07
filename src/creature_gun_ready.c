/* creature_gun_ready 0x122ec8: whether the creature's gun may fire: its held weapon's wait is 0 or
 * less (the alternate wait when the weapon's mode_flags is negative); with no weapon, true unless it is type 0x1f. */
#include "creature.h"
#include "weapon.h"

int creature_gun_ready(Creature *creature)
{
    Weapon *weapon = (Weapon *)creature->weapon;
    float wait;

    if (!weapon || !actor_is_weapon(weapon))
        return creature->type != 0x1f;
    weapon = (Weapon *)creature->weapon;
    if ((int)weapon->mode_flags >= 0)
        wait = weapon->wait;
    else
        wait = weapon->alt_wait;
    return wait <= 0.0f;
}

/* weapon_delete 0x145ed0: deletes the effect actor it made and stops its
 * running effect. */
#include "effect.h"
#include "weapon.h"


void weapon_delete(Weapon *weapon)
{
    if (weapon->effect_actor)
        actor_delete(weapon->effect_actor);
    effect_stop(weapon->effect_handle, 0);
}

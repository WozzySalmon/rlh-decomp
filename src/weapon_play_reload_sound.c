/* weapon_play_reload_sound 0x1456a8: plays the weapon's reload sound on it. */
#include "weapon.h"
#include "gameplay.h"

int weapon_play_reload_sound(Weapon *weapon)
{
    return actor_play_sound(weapon->reload_sound, &weapon->actor, 0, 0, 0.0f, 0.0f);
}

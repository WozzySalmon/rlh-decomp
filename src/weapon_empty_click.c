/* weapon_empty_click 0x1455f8: , since actor_play_sound's parameters are in the original's order (pass 2.
 * Plays the sound after the weapon's reload sound (reload_sound + 1; inferred: the dry-fire click) at the weapon, with
 * no extra arguments (verified from the disassembly). */
#include "weapon.h"

void weapon_empty_click(Weapon *weapon)
{
    actor_play_sound(weapon->reload_sound + 1, &weapon->actor, 0, 0.0f, 0.0f, 0);
}

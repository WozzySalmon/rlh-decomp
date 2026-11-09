/* weapon_empty_click 0x1455f8: UNCHECKED (match_check.py: NO MATCH, 2 words differ, ours 8 words, original 8; the float zero copy `mov.s f13,f12` comes after the a3 clear in ours, before it in the original; same words otherwise).
 * Plays the sound after the weapon's reload sound (reload_sound + 1; inferred: the dry-fire click) at the weapon, with no extra arguments (verified from the disassembly). */
#include "weapon.h"

void weapon_empty_click(Weapon *weapon)
{
    actor_play_sound(weapon->reload_sound + 1, &weapon->actor, 0, 0, 0.0f, 0.0f);
}

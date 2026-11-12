/* weapon_play_reload_sound 0x1456a8: byte for byte the original's (match_check.py: MATCH, 2026-11-12, adopted).
 * Plays the weapon's reload sound on it.
 * The original returns nothing: the call is a `j` tail jump and v0 is never set, and neither of its two callers reads a
 * result, so the function is void. */
#include "weapon.h"
#include "gameplay.h"

void weapon_play_reload_sound(Weapon *weapon)
{
    actor_play_sound(weapon->reload_sound, &weapon->actor, 0, 0.0f, 0.0f, 0);
}

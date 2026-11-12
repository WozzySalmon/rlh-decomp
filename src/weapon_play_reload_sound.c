/* weapon_play_reload_sound 0x1456a8: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the function returns nothing (the original tail-jumps its one call, v0 never set, and neither caller reads a result)).
 * Plays the weapon's reload sound on it.
 * The original returns nothing: the call is a `j` tail jump and v0 is never set, and neither of its two callers reads a
 * result, so the function is void. weapon.h still declares it int; the definition renames that declaration until the
 * header proposal (build/pass2/r020/proposal/) is taken, then this #define can go. */
#define weapon_play_reload_sound weapon_play_reload_sound_decl_int
#include "weapon.h"
#undef weapon_play_reload_sound
#include "gameplay.h"

void weapon_play_reload_sound(Weapon *weapon)
{
    actor_play_sound(weapon->reload_sound, &weapon->actor, 0, 0.0f, 0.0f, 0);
}

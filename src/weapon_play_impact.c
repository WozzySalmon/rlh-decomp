/* weapon_play_impact 0x145660: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Plays one of the three sounds starting at
 * `sound`, chosen at random, at a position. */
#include "weapon.h"
#include "rand.h"


void weapon_play_impact(RwV3d *position, int sound)
{
    actor_play_sound(rand_int_range(sound, sound + 2), 0, (int)position, 0.0f, 0.0f, 0);
}

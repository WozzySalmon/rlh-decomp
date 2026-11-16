/* weapon_play_impact_variant 0x145618: byte for byte the original's (match_check.py: MATCH, 2026-11-12, the header
 * makes it void: the original's last instruction is the tail jump j actor_play_sound, which GCC 2.9 only makes for
 * a call whose result is unused).
 * Plays one of the three sounds
 * starting at `sound`, chosen at random, on the actor. */
#include "weapon.h"
#include "rand.h"


void weapon_play_impact_variant(Actor *actor, int sound)
{
    actor_play_sound(rand_int_range(sound, sound + 2), actor, 0, 0.0f, 0.0f, 0);
}

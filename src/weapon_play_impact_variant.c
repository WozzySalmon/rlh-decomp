/* weapon_play_impact_variant 0x145618: plays one of the three sounds
 * starting at `sound`, chosen at random, on the actor. */
#include "weapon.h"

int rand_int_range(int low, int high);   /* 0x1cf6a0 */

int weapon_play_impact_variant(Actor *actor, int sound)
{
    return actor_play_sound(rand_int_range(sound, sound + 2), actor, 0, 0, 0.0f, 0.0f);
}

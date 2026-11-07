/* weapon_play_impact 0x145660: plays one of the three sounds starting at
 * `sound`, chosen at random, at a position. */
#include "weapon.h"

int rand_int_range(int low, int high);   /* 0x1cf6a0 */

void weapon_play_impact(RwV3d *position, int sound)
{
    actor_play_sound(rand_int_range(sound, sound + 2), 0, (int)position, 0, 0.0f, 0.0f);
}

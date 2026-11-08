/* formation_speed 0x1269c0: the speed factor of the creature's formation; 1.0 when it is in none. */
#include "creature.h"

float formation_speed(Creature *creature)
{
    if ((unsigned int)creature->formation_index >= 32)
        return 1.0f;
    return formation_rows[creature->formation_index].speed;
}

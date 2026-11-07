/* creature_is_down 0x116790: whether the AI state is a hit reaction or
 * fall (0x8000008, 0x8000027, 0x1800000b). */
#include "creature.h"

int creature_is_down(Creature *creature)
{
    int state = creature->state;

    if (state == 0x8000008 || state == 0x8000027 || state == 0x1800000b)
        return 1;
    return 0;
}

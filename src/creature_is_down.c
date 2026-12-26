/* creature_is_down 0x116790: Whether the AI state is a hit reaction or fall (CREATURE_STATE_KNOCKED,
 * CREATURE_STATE_SIDE_HIT, CREATURE_STATE_GET_UP). */
#include "creature.h"

int creature_is_down(Creature *creature)
{
    int state = creature->state;
    int down;

    down = state == CREATURE_STATE_KNOCKED || state == CREATURE_STATE_SIDE_HIT || state == CREATURE_STATE_GET_UP;   /* nudge: the test as a value */
    if (down)
        return 1;
    return 0;
}

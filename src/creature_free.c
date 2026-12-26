/* creature_free 0x124f80: Clears the global flag at 0x2b36c0 when the creature freed is the one saved beside it
 * (+0x10). */
#include "creature.h"

void creature_free(Creature *creature)
{
    if (creature == creature_track.creature)
        creature_track.levels = 0;
}

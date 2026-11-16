/* creature_is_down 0x116790: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since the change
 * decomp-permuter found (2026-11-13; research/permuter/tries/creature_is_down.c)).
 * Whether the AI state is a hit reaction or
 * fall (0x8000008, 0x8000027, 0x1800000b). */
#include "creature.h"

int creature_is_down(Creature *creature)
{
    int state = creature->state;
    int down;

    down = state == 0x8000008 || state == 0x8000027 || state == 0x1800000b;   /* nudge: the test as a value */
    if (down)
        return 1;
    return 0;
}

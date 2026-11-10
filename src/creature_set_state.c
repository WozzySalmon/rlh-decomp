/* creature_set_state 0x122e78: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Sets the AI state. A creature with override_state always goes to 0x11;
 * 0x8000001 becomes 0x13; asking for 0x1a while already in it gives 0xd; else the state asked. */
#include "creature.h"

void creature_set_state(Creature *creature, int state)
{
    if (creature->override_state) {
        creature->state = 0x11;
        return;
    }
    if (state == 0x8000001) {
        creature->state = 0x13;
        return;
    }
    if (state == creature->state && state == 0x1a) {
        creature->state = 0xd;
        return;
    }
    creature->state = state;
}

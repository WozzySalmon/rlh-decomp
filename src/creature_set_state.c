/* creature_set_state 0x122e78: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Sets the AI state. A creature with override_state always goes to
 * CREATURE_STATE_ACTIONS; CREATURE_STATE_MELEE becomes CREATURE_STATE_ATTACK;
 * asking for CREATURE_STATE_WAIT while already in it gives CREATURE_STATE_IDLE;
 * else the state asked. */
#include "creature.h"

void creature_set_state(Creature *creature, int state)
{
    if (creature->override_state) {
        creature->state = CREATURE_STATE_ACTIONS;
        return;
    }
    if (state == CREATURE_STATE_MELEE) {
        creature->state = CREATURE_STATE_ATTACK;
        return;
    }
    if (state == creature->state && state == CREATURE_STATE_WAIT) {
        creature->state = CREATURE_STATE_IDLE;
        return;
    }
    creature->state = state;
}

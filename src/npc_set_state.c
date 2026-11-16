/* npc_set_state 0x135520: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Sets the character's state; with a script action list pending (+0x1b4) it goes to NPC_STATE_SCRIPT
 * (run the list) instead. */
#include "npc.h"

void npc_set_state(Actor *actor, int state)
{
    Npc *npc = (Npc *)actor;

    if (npc->script != 0)
        npc->state = NPC_STATE_SCRIPT;
    else
        npc->state = state;
}

/* player_end_state 0x139828: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Ends a state: to PLAYER_SCRIPTED if script actions are
 * pending, else to `state`. */
#include "player.h"

void player_end_state(Player *p, int state)
{
    if (p->script)
        p->state = PLAYER_SCRIPTED;
    else
        p->state = state;
}

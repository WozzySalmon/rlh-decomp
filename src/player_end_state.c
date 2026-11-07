/* player_end_state 0x139828: ends a state: to 0xc if script actions are
 * pending, else to `state`. */
#include "player.h"

void player_end_state(Player *p, int state)
{
    if (p->script)
        p->state = PLAYER_SCRIPTED;
    else
        p->state = state;
}

/* actor_play_anim 0x193fb0: Script action: sends the actor message 0x1d (0x1e when `flag` is set) with the animation
 * id as data; `extra` rides along as the fifth argument (inferred).
 * Written this way to match: the two messages written as an if/else with the call in each arm, not a selected value:
 * the original has both call sites. */
#include "path.h"

void actor_play_anim(Actor *actor, int anim, int flag, void *extra)
{
    int id = anim;

    if (flag)
        actor_send_message(actor, 0, 0x1e, (int)&id, extra);
    else
        actor_send_message(actor, 0, 0x1d, (int)&id, extra);
}

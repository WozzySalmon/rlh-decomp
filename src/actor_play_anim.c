/* actor_play_anim 0x193fb0: script action: sends the actor message 0x1d
 * (0x1e when `flag` is set) with the animation id as data; `extra` rides
 * along as the fifth argument (inferred). */
#include "path.h"

void actor_play_anim(Actor *actor, int anim, int flag, void *extra)
{
    int id = anim;

    actor_send_message(actor, 0, flag ? 0x1e : 0x1d, (int)&id, extra);
}

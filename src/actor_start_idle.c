/* actor_start_idle 0x198f00: starts the idle clip (1, mode 0x11) unless it is playing, and zeroes the actor's
 * per-update movement offset. */
#include "npc.h"

void actor_start_idle(Actor *actor)
{
    if (actor->anim->clip != 1)
        actor_start_clip(actor, 1, 0x11);
    actor->velocity.x = 0.0f;
    actor->velocity.y = 0.0f;
    actor->velocity.z = 0.0f;
}

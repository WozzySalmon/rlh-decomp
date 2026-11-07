/* actor_alive 0x1411e0: the actor exists, has health above 0 and its flag bit 0 is clear. */
#include "scene_mgr.h"

int actor_alive(Actor *actor)
{
    if (actor == 0)
        return 0;
    if (ACTOR_HEALTH(actor) <= 0)
        return 0;
    return !(actor->flags & 1);
}

/* actor_upper_done 0x192130: whether the upper clip has stopped playing. */
#include "actor.h"

int actor_upper_done(Actor *actor)
{
    return actor->anim->upper_playing == 0;
}

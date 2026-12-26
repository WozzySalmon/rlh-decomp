/* actor_upper_clip_frame 0x192120: The upper clip's frame counter. */
#include "actor.h"

int actor_upper_clip_frame(Actor *actor)
{
    return actor->anim->upper_frame;
}

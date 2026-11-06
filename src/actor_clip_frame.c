/* actor_clip_frame 0x192110: the lower clip's frame counter. */
#include "actor.h"

int actor_clip_frame(Actor *actor)
{
    return actor->anim->frame;
}

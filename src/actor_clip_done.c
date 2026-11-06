/* actor_clip_done 0x1920e0: whether the lower clip has stopped playing;
 * when it has, the play-once flag is cleared. */
#include "actor.h"

int actor_clip_done(Actor *actor)
{
    int done = actor->anim->playing == 0;

    if (done)
        actor->flags &= ~ACTOR_CLIP_ONCE;
    return done;
}

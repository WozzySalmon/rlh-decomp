/* actor_upper_event 0x192190: like actor_clip_on_event_frame for the
 * upper clip. */
#include "actor.h"
#include "anim.h"


int actor_upper_event(Actor *actor)
{
    if (actor->anim->upper_playing == 0)
        return 0;
    return actor_upper_clip_frame(actor) == ((ClipRecord *)actor->anim->upper_record)->event_frame;
}

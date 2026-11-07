/* actor_clip_on_event_frame 0x192140: 1 when the lower clip is playing
 * and on the frame its record names (inferred: the event frame). */
#include "actor.h"

int actor_clip_frame(Actor *actor);   /* 0x192110 */

int actor_clip_on_event_frame(Actor *actor)
{
    if (actor->anim->playing == 0)
        return 0;
    return actor_clip_frame(actor) == actor->anim->record->event_frame;
}

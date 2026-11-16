/* actor_clip_on_event_frame 0x192140: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since the
 * 0/1 result is a local starting at 0 (the original builds it in a0 and copies it to v0 at the end), not two
 * returns).
 * 1 when the lower clip is playing
 * and on the frame its record names (inferred: the event frame). */
#include "actor.h"
#include "anim.h"


int actor_clip_on_event_frame(Actor *actor)
{
    int on_frame = 0;

    if (actor->anim->playing != 0)
        on_frame = actor_clip_frame(actor) == actor->anim->record->event_frame;
    return on_frame;
}

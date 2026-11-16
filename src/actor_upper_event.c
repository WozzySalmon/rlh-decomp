/* actor_upper_event 0x192190: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since the 0/1
 * result is a local starting at 0 (the original builds it in a0 and copies it to v0 at the end), not two returns).
 * Like actor_clip_on_event_frame for the
 * upper clip. */
#include "actor.h"
#include "anim.h"


int actor_upper_event(Actor *actor)
{
    int on_frame = 0;

    if (actor->anim->upper_playing != 0)
        on_frame = actor_upper_clip_frame(actor) == ((ClipRecord *)actor->anim->upper_record)->event_frame;
    return on_frame;
}

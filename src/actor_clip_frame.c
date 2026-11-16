/* actor_clip_frame 0x192110: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * The lower clip's frame counter. */
#include "actor.h"

int actor_clip_frame(Actor *actor)
{
    return actor->anim->frame;
}

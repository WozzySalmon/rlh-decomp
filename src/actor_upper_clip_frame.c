/* actor_upper_clip_frame 0x192120: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * The upper clip's frame counter. */
#include "actor.h"

int actor_upper_clip_frame(Actor *actor)
{
    return actor->anim->upper_frame;
}

/* actor_upper_done 0x192130: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Whether the upper clip has stopped playing. */
#include "actor.h"

int actor_upper_done(Actor *actor)
{
    return actor->anim->upper_playing == 0;
}

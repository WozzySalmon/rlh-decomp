/* camera_store_follow_target 0x193148: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Remembers the actor the camera follows (verified). */
#include "path.h"

void camera_store_follow_target(Actor *actor)
{
    camera_follow_actor = actor;
}

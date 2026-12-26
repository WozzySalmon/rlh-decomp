/* camera_store_follow_target 0x193148: Remembers the actor the camera follows (verified). */
#include "path.h"

void camera_store_follow_target(Actor *actor)
{
    camera_follow_actor = actor;
}

/* camera_follow_target 0x193150: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * The actor the camera follows (verified). */
#include "path.h"

Actor *camera_follow_target(void)
{
    return camera_follow_actor;
}

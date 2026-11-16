/* camera_set_follow_target 0x1931e8: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * A jump into camera_store_follow_target (verified). */
#include "path.h"
#include "camera.h"


void camera_set_follow_target(Actor *actor)
{
    camera_store_follow_target(actor);
}

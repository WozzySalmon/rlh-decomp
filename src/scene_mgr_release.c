/* scene_mgr_release 0x141a88: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Clears the started-scene-manager pointer on release (verified). */
#include "scene_mgr.h"

void scene_mgr_release(Actor *actor)
{
    scene_mgr_current = 0;
}

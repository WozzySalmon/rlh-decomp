/* scene_mgr_message 0x141a90: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Message 0x29 starts the scene (handled); everything else is not handled. */
#include "scene_mgr.h"

int scene_mgr_message(Actor *actor, int a1, int message, void *data, void *data2)
{
    if (message == 0x29) {
        scene_mgr_start((SceneMgr *)actor);
        return 1;
    }
    return 0;
}

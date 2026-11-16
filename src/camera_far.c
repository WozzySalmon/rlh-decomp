/* camera_far 0x1a0530: byte for byte the original's (match_check.py: MATCH, 2026-11-11, written).
 * The far plane distance camera_set_far stored (verified from the words). */
#include "camera.h"
#include "camera_scene.h"

float camera_far(Camera *camera)
{
    return game_far_plane;
}

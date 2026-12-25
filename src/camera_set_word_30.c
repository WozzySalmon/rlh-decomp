/* camera_set_word_30 0x1a0700: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Stores a float in the camera's word at +0x30. */
#include "camera.h"

void camera_set_word_30(Camera *camera, float value)
{
    camera->scene_distance = value;
}

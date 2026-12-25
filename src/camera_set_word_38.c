/* camera_set_word_38 0x1a0710: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Stores a word at the camera's +0x38. */
#include "camera.h"

void camera_set_word_38(Camera *camera, int value)
{
    camera->scene_spline = value;
}

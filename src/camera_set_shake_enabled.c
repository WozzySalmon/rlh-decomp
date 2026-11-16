/* camera_set_shake_enabled 0x1a0718: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Stores the camera's shake-enabled flag. */
#include "camera.h"

void camera_set_shake_enabled(Camera *camera, int flag)
{
    camera->shake_enabled = flag;
}

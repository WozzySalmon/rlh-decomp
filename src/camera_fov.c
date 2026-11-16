/* camera_fov 0x1a0708: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * The view angle camera_set_view_window stored. */
#include "camera.h"

float camera_fov(Camera *camera)
{
    return camera->fov;
}

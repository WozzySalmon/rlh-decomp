/* camera_reset_menu 0x19fb80: byte for byte the original's (match_check.py: MATCH, 2026-11-09).
 * Resets the camera (camera_reset) and clears its debug_draw_enabled word (verified: disassembly); returns the
 * camera (verified). */
#include "camera.h"

Camera *camera_reset_menu(Camera *camera)
{
    camera_reset(camera);
    camera->debug_draw_enabled = 0;
    return camera;
}

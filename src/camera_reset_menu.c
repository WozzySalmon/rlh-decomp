/* camera_reset_menu 0x19fb80: byte for byte the original's (match_check.py: MATCH, 2026-11-09).
 * Resets the camera (camera_reset) and clears its word at +0xc4 (verified: disassembly); returns the camera (verified). */
#include "camera.h"

Camera *camera_reset_menu(Camera *camera)
{
    camera_reset(camera);
    *(int *)((char *)camera + 0xc4) = 0;   /* Camera.unknown_c4 (open) */
    return camera;
}

/* screen_set_camera_active 0x172ed8: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Stores the camera-active flag. */
#include "screen.h"

void screen_set_camera_active(int flag)
{
    screen_camera_active = flag;
}

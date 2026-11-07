/* screen_set_camera_active 0x172ed8: stores the camera-active flag. */
#include "screen.h"

void screen_set_camera_active(int flag)
{
    screen_camera_active = flag;
}

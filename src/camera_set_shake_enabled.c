/* camera_set_shake_enabled 0x1a0718: stores the camera's shake-enabled flag. */
#include "camera.h"

void camera_set_shake_enabled(Camera *camera, int flag)
{
    camera->shake_enabled = flag;
}

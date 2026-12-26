/* camera_set_word_38 0x1a0710: Stores a word at the camera's +0x38. */
#include "camera.h"

void camera_set_word_38(Camera *camera, int value)
{
    camera->scene_spline = value;
}

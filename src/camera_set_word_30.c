/* camera_set_word_30 0x1a0700: Stores a float in the camera's word at +0x30. */
#include "camera.h"

void camera_set_word_30(Camera *camera, float value)
{
    camera->scene_distance = value;
}

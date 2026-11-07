/* camera_eye_position 0x1a0588: copies the camera's eye (the original also returns out). */
#include "sound.h"
#include "camera.h"

void camera_eye_position(RwV3d *out, void *camera_in)
{
    Camera *camera = camera_in;

    out->x = camera->eye.x;
    out->y = camera->eye.y;
    out->z = camera->eye.z;
}

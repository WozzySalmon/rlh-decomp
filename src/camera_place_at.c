/* camera_place_at 0x1a0358: puts the camera's eye at a point, rebuilds the eye offset and the world section; returns the section. */
#include "camera.h"

void world_section_at(Camera *camera);

int camera_place_at(Camera *camera, float x, float y, float z)
{
    camera->placed = 1;
    camera->eye.x = x;
    camera->eye.y = y;
    camera->eye.z = z;
    camera_update_eye_offset(camera);
    world_section_at(camera);
    return camera->section;
}

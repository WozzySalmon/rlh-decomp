/* camera_set_far 0x1a0520: stores the far plane and sets it on the game view (a tail call). */
#include "camera.h"

void RwCameraSetFarClipPlane(void *camera, float distance) AT(0x2420d0);

void camera_set_far(Camera *camera, float distance)
{
    game_far_plane = distance;
    RwCameraSetFarClipPlane(game_view, distance);
}

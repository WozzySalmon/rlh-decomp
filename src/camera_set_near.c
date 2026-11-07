/* camera_set_near 0x1a0510: stores the near plane and sets it on the game view (a tail call). */
#include "camera.h"

void RwCameraSetNearClipPlane(void *camera, float distance) AT(0x241ff8);

void camera_set_near(Camera *camera, float distance)
{
    game_near_plane = distance;
    RwCameraSetNearClipPlane(game_view, distance);
}

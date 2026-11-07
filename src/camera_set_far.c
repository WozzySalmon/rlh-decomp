/* camera_set_far 0x1a0520: stores the far plane and sets it on the game view (a tail call). */
#include "camera.h"
#include "renderware.h"


void camera_set_far(Camera *camera, float distance)
{
    game_far_plane = distance;
    RwCameraSetFarClipPlane(game_view, distance);
}

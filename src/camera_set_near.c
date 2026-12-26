/* camera_set_near 0x1a0510: Stores the near plane and sets it on the game view (a tail call). */
#include "camera.h"
#include "renderware.h"
OWN(0x410244, void *game_view);   /* reached gp-relative in the original (own_fix.py) */


void camera_set_near(Camera *camera, float distance)
{
    game_near_plane = distance;
    RwCameraSetNearClipPlane(game_view, distance);
}

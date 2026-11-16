/* camera_set_far 0x1a0520: byte for byte the original's (match_check.py: MATCH, 2026-11-12, its own gp-relative
 * globals declared OWN (own_fix.py)).
 * Stores the far plane and sets it on the game view (a tail call). */
#include "camera.h"
#include "renderware.h"
OWN(0x410244, void *game_view);   /* reached gp-relative in the original (own_fix.py) */


void camera_set_far(Camera *camera, float distance)
{
    game_far_plane = distance;
    RwCameraSetFarClipPlane(game_view, distance);
}

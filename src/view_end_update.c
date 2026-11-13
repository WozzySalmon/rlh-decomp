/* view_end_update 0x1d0390: byte for byte the original's (match_check.py: MATCH, 2026-11-13, written).
 * Ends the drawing camera's update once the frame is drawn (verified: the whole function is
 * game_view handed to RwCameraEndUpdate, as a sibling call). */
#include "camera.h"
#include "renderware.h"

void view_end_update(void)
{
    RwCameraEndUpdate(game_view);
}

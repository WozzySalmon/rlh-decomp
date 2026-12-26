/* view_end_update 0x1d0390: Ends the drawing camera's update once the frame is drawn (verified: the whole function is
 * game_view handed to RwCameraEndUpdate, as a sibling call). */
#include "camera.h"
#include "renderware.h"

void view_end_update(void)
{
    RwCameraEndUpdate(game_view);
}

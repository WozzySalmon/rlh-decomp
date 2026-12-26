/* view_clear_depth 0x1cfc98: Clears the game view camera's depth buffer, leaving the colour buffer and the stencil
 * (RwCameraClear's flags 2). */
#include "camera.h"
#include "renderware.h"

void view_clear_depth(void)
{
    RwCameraClear(game_view, 0, 2);
}

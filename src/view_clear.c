/* view_clear 0x1d0318: byte for byte the original's (match_check.py: MATCH, 2026-11-13, written).
 * Clears the drawing camera: to the fog colour while the game state is 5, and to this file's
 * own clear colour (black with alpha 255: the bytes at 0x410628) otherwise; the clear flags are 3 (verified from the
 * words; what state 5 is, and what flags 3 means to RenderWare, are open). */
#include "screen.h"
#include "screenfx.h"
#include "camera.h"
#include "renderware.h"
OWN(0x410628, RwRGBA view_clear_colour);   /* the original's own clear colour, read gp-relative here (own_fix.py) */
OWN(0x410630, unsigned char fog_colour[3]);   /* the original's own fog colour (its bare reference is gp-relative; the bytes in the ELF are 0, 0, 0, 255) */

void view_clear(void)
{
    void *view = game_view;

    if (game_state == 5)
        RwCameraClear(view, fog_colour, 3);
    else
        RwCameraClear(view, &view_clear_colour, 3);
}

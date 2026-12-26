/* static_draw 0x1ba0a0: Draws the screen static overlay when it is on: static_overlay_draw's two corner vectors, the
 * random seed and the mode from the screen static record, and its strength as the alpha (inferred: the overlay's
 * pipeline callbacks read the four as they are stored; rand()'s value is only kept, so what it does with it is open).
 * Returns nothing: the call is the function's last statement (verified: the `j` at +0x40, a sibling call; the caller
 * reads v0 from neither).
 * static_overlay_draw takes its float before its fourth int: the original's argument moves put it there. */
#include "screenfx.h"
#include "overlay.h"
#include "system.h"
#include "renderware.h"

void static_draw(void)
{
    if (screen_static.id == 0)
        return;
    static_overlay_draw((RwV2d *)screen_static.corner_a, (RwV2d *)screen_static.corner_b, rand(),
                        screen_static.strength, screen_static.mode);
}

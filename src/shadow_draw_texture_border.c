/* shadow_draw_texture_border 0x153730: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Draws the five-vertex outline around the shadow texture (render states set, then the one the caller had
 * restored) to clear its edges. */
#include "shadow.h"

void shadow_draw_texture_border(void)
{
    int saved;

    RwRenderStateGet(rwRENDERSTATETEXTURERASTER, &saved);
    RwRenderStateSet(rwRENDERSTATETEXTURERASTER, 0);
    RwRenderStateSet(rwRENDERSTATEZTESTENABLE, 0);
    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, 0);
    RwRenderStateSet(rwRENDERSTATEFOGENABLE, 0);
    RwRenderStateSet(rwRENDERSTATEDESTBLEND, rwBLENDZERO);
    RwRenderStateSet(rwRENDERSTATESRCBLEND, rwBLENDONE);
    RwIm2DRenderPrimitive(2, shadow_border_vertices, 5);
    RwRenderStateSet(rwRENDERSTATETEXTURERASTER, saved);
    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, 1);
    RwRenderStateSet(rwRENDERSTATEZTESTENABLE, 1);
}

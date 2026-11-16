/* shadow_draw_texture_border 0x153730: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Draws the five-vertex outline around the shadow texture (render states set, then the one the caller had
 * restored) to clear its edges. */
#include "shadow.h"

void shadow_draw_texture_border(void)
{
    int saved;

    RwRenderStateGet(1, &saved);
    RwRenderStateSet(1, 0);
    RwRenderStateSet(6, 0);
    RwRenderStateSet(8, 0);
    RwRenderStateSet(14, 0);
    RwRenderStateSet(11, 1);
    RwRenderStateSet(10, 2);
    RwIm2DRenderPrimitive(2, shadow_border_vertices, 5);
    RwRenderStateSet(1, saved);
    RwRenderStateSet(8, 1);
    RwRenderStateSet(6, 1);
}

/* screen_sprite_draw 0x1d1148: byte for byte the original's (match_check.py: MATCH, 2026-11-13, written; its
 * sibling routine at 0x1d1160 is the file's static function, compared with it).
 * Draws the screen sprite of texture slot `index`: the quad screen_sprite_set built
 * (screen_sprite_vertices), as the immediate-mode primitive 5 with the 2D render states (blend and depth test
 * states 6, 7, 8, 12 and 9 set, the texture state 1 set to the slot's raster, then 6 and 8 set back on; roles
 * inferred, words verified). The first 0x18 bytes look the slot's texture up in bitmap_slots and jump into the
 * second function that follows, a static one (the original's sibling call), which draws nothing when the slot is
 * empty. */
#include "screen.h"
#include "screen_sprite.h"
#include "bitmap.h"
#include "renderware.h"

static void screen_sprite_quad_draw(int *texture);

void screen_sprite_draw(int index)
{
    screen_sprite_quad_draw(bitmap_slots[index]);
}

static void screen_sprite_quad_draw(int *texture)
{
    if (texture == 0)
        return;
    RwRenderStateSet(rwRENDERSTATESHADEMODE, rwSHADEMODEFLAT);
    RwRenderStateSet(rwRENDERSTATEZTESTENABLE, 0);
    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, 0);
    RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, 0);
    RwRenderStateSet(rwRENDERSTATETEXTUREFILTER, rwFILTERLINEAR);
    RwRenderStateSet(rwRENDERSTATETEXTURERASTER, *texture);
    RwIm2DRenderPrimitive(5, screen_sprite_vertices, 4);
    RwRenderStateSet(rwRENDERSTATEZTESTENABLE, 1);
    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, 1);
}

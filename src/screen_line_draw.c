/* screen_line_draw 0x1d0b88: UNCHECKED (match_check.py: NO MATCH, 20 words differ, ours 127 words, original 127;
 * the colour pointer is kept in s1 where the original has s0, and with it the instructions around the choice of
 * the colour shift by one; 2026-11-20: was a forced match, its register pin dropped by the owner's rule of
 * 2026-11-19). The forced match's notes: the colour pointer pinned to s0 (the allocator ranks the second vertex's
 * pointer above it), and the original's two do/while(0) blocks, which 8-align the labels after them.
 * Draws one screen-space line between (x0, y0) and (x1, y1) with the caller's 4-byte
 * colour, or the default line colour from 0x410668 when the caller passes none. Its two immediate-mode vertices take
 * the near screen depth and 1/near of game_view as reciprocal depth, and the colour's four bytes become 0..255
 * floats; the render states around the draw are set so the line is flat, unlit, unfogged and unblended (verified
 * from the words; the render state numbers and the GS register meanings are inferred). */
#include "ui_draw.h"
#include "renderware.h"
#include "camera.h"

void screen_line_draw(int x0, int y0, int x1, int y1, const unsigned char *colour)
{
    RwRGBA default_colour;
    const unsigned char *c;   /* the colour pointer: the original keeps it in s0 and the second vertex's pointer in s1 */
    RwIm2DVertex *v;
    RwIm2DVertex *w;
    float rhw;

    /* the original copies the default colour to the stack whatever it draws (its lwl/lwr pair, verified) and
     * points at the copy only when the argument is null */
    default_colour = screen_line_colour;
    c = (const unsigned char *)&default_colour;
    if (colour)
        c = colour;
    rhw = 1.0f / ((RwCamera *)game_view)->near_plane;
    v = &screen_line_vertices[0];
    v->x = (float)x0;
    v->y = (float)y0;
    v->z = RwIm2DGetNearScreenZ();
    v->colour[0] = c[0];
    v->colour[1] = c[1];
    v->colour[2] = c[2];
    v->colour[3] = c[3];
    /* the original keeps these two blocks apart: each do/while(0) 8-aligns the label after it, and without them
     * the block order and the second vertex's stores move (verified: 59 of the 127 words differ without them) */
    do {
        v->rhw = rhw;
        w = v + 1;
        w->x = (float)x1;
        w->y = (float)y1;
        do {
            w->z = RwIm2DGetNearScreenZ();
            w->colour[0] = c[0];
            w->colour[1] = c[1];
            w->colour[2] = c[2];
            w->colour[3] = c[3];
        } while (0);
        w->rhw = rhw;
        RwRenderStateSet(rwRENDERSTATESHADEMODE, rwSHADEMODEFLAT);
        RwRenderStateSet(rwRENDERSTATEZTESTENABLE, 0);
        RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, 0);
        RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, 1);
        RwRenderStateSet(rwRENDERSTATETEXTUREFILTER, rwFILTERLINEAR);
        RwRenderStateSet(rwRENDERSTATETEXTURERASTER, 0);
        RwIm2DRenderLine(v, 2, 0, 1);
    } while (0);
    RwRenderStateSet(rwRENDERSTATEZTESTENABLE, 1);
    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, 1);
}

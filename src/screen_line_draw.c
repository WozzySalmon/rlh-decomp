/* screen_line_draw 0x1d0b88: byte for byte the original's (match_check.py: MATCH, 2026-11-22).
 * Draws one screen-space line between (x0, y0) and (x1, y1) with the caller's 4-byte colour, or the default line
 * colour from 0x410668 when the caller passes none. Its two immediate-mode vertices take the near screen depth
 * and 1/near of game_view as reciprocal depth, and the colour's four bytes become 0..255 floats; the render states
 * around the draw are set so the line is flat, unlit, unfogged and unblended (verified from the words; the render
 * state numbers and the GS register meanings are inferred). */
#include "ui_draw.h"
#include "renderware.h"
#include "camera.h"

void screen_line_draw(int x0, int y0, int x1, int y1, const unsigned char *colour)
{
    RwRGBA default_colour;
    const unsigned char *c;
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
    /* nudge: RenderWare's RwIm2DVertexSetIntRGBA macro wraps each vertex's four colour stores in do/while(0),
     * keeping c in s0 and w in s1 */
    do {
        v->colour[0] = c[0];
        v->colour[1] = c[1];
        v->colour[2] = c[2];
        v->colour[3] = c[3];
    } while (0);
    v->rhw = rhw;
    w = v + 1;
    w->x = (float)x1;
    w->y = (float)y1;
    w->z = RwIm2DGetNearScreenZ();
    do {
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
    RwRenderStateSet(rwRENDERSTATEZTESTENABLE, 1);
    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, 1);
}

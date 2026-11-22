/* fade_draw 0x1d1798: byte for byte the original's (match_check.py: MATCH, 2026-11-21).
 * Draws the screen fade as one black quad over the whole 512 x 448 screen, every frame. Takes
 * 1/30 off the fade's time left (stopping at 0), works out the quad's alpha from the time left over the total
 * (fading to black: 255 minus that share of 255; from black: that share of 255), sets the 2D render states and
 * draws the four corners (0,448), (512,448), (512,0), (0,0) as primitive 5 with the engine's near screen z and
 * reciprocal near distance, black with that alpha, then sets states 6 and 8 back on (verified from the words; the
 * render states' roles inferred). */
#include "screenfx.h"
#include "shadow.h"
#include "renderware.h"

OWN(0x41063c, float fade_time_left);   /* reached gp-relative in the original (own_fix.py) */
OWN(0x410640, int fade_out);
OWN(0x4112c4, float fade_total);

/* RenderWare's RwIm2DVertexSetIntRGBA macro (MACRO_START/MACRO_STOP);
 * nudge: do-while(0) stops the scheduler hoisting the alpha, rhw, and
 * 448.0f/512.0f setups above the colour stores. */
#define SET_RGBA(vert, r, g, b, a) do { \
    (vert).colour[0] = (float)(r);      \
    (vert).colour[1] = (float)(g);      \
    (vert).colour[2] = (float)(b);      \
    (vert).colour[3] = (float)(a);      \
} while (0)

void fade_draw(void)
{
    ShadowQuadVertex v[4];
    float rhw, alpha;

    RwRenderStateSet(rwRENDERSTATEFOGENABLE, 0);
    fade_time_left -= 1.0f / 30.0f;
    rhw = 1.0f / ((RwCamera *)game_view)->near_plane;
    if (fade_time_left < 0.0f)
        fade_time_left = 0.0f;
    if (fade_out)
        alpha = 255.0f - fade_time_left / fade_total * 255.0f;
    else
        alpha = fade_time_left / fade_total * 255.0f;
    v[0].position.z = RwIm2DGetNearScreenZ();
    v[1].position.z = RwIm2DGetNearScreenZ();
    v[2].position.z = RwIm2DGetNearScreenZ();
    v[3].position.z = RwIm2DGetNearScreenZ();

    SET_RGBA(v[0], 0, 0, 0, alpha);
    SET_RGBA(v[1], 0, 0, 0, alpha);
    SET_RGBA(v[2], 0, 0, 0, alpha);
    SET_RGBA(v[3], 0, 0, 0, alpha);
    v[0].rhw = rhw;
    v[1].rhw = rhw;
    v[2].rhw = rhw;
    v[3].rhw = rhw;

    v[0].position.x = 0.0f;
    v[0].position.y = 448.0f;
    v[1].position.x = 512.0f;
    v[1].position.y = 448.0f;
    v[2].position.x = 512.0f;
    v[2].position.y = 0.0f;
    v[3].position.x = 0.0f;
    v[3].position.y = 0.0f;
    RwRenderStateSet(rwRENDERSTATESHADEMODE, rwSHADEMODEFLAT);
    RwRenderStateSet(rwRENDERSTATEZTESTENABLE, 0);
    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, 0);
    RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, 1);
    RwRenderStateSet(rwRENDERSTATETEXTURERASTER, 0);
    RwIm2DRenderPrimitive(5, v, 4);
    RwRenderStateSet(rwRENDERSTATEZTESTENABLE, 1);
    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, 1);
}

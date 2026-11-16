/* letterbox_draw 0x1d05a0: draws the cinematic letterbox as two black bars over the 512 x 448 frame, each four
 * immediate-mode vertices at the near screen depth, reciprocal depth 1/near of game_view and opaque black, drawn as
 * one primitive each. The top bar runs from the frame's top down to the height `amount * 56 / total`; the bottom bar
 * mirrors it from the frame's bottom up. Its last render state hands the fog's enable flag back. (Verified from the
 * words; the state numbers are inferred from the calls' order.) */
#include "screenfx.h"
#include "camera.h"
#include "renderware.h"
/* The original's own small data: the fog's enable flag is read gp-relative (verified from the words). */
OWN(0x410618, int fog_enabled);

void letterbox_draw(float amount, float total)
{
    RwIm2DVertex quad[8];
    RwIm2DVertex *top;
    RwIm2DVertex *bottom;
    float rhw;
    float bar;
    float rest;
    int i;

    top = &quad[0];
    bottom = &quad[4];
    rhw = 1.0f / *(float *)((char *)game_view + 0x80);
    for (i = 3; i >= 0; i--) {
        top->z = RwIm2DGetNearScreenZ();
        top->colour[0] = 0.0f;
        top->colour[1] = 0.0f;
        top->colour[2] = 0.0f;
        top->colour[3] = 255.0f;
        top->rhw = rhw;
        bottom->z = RwIm2DGetNearScreenZ();
        bottom->colour[0] = 0.0f;
        bottom->colour[1] = 0.0f;
        bottom->colour[2] = 0.0f;
        bottom->colour[3] = 255.0f;
        bottom->rhw = rhw;
        bottom++;
        top++;
    }
    bar = amount * 56.0f / total;
    rest = 448.0f - bar;
    /* the two bars' corners: quad[0..3] (0, bar) (512, bar) (512, 0) (0, 0) and quad[4..7]
     * (0, 448) (512, 448) (512, 448 - bar) (0, 448 - bar). The statements' order below is the one the
     * original's code stores them in, kept because it is the closest attempt (12 words of the loop's
     * pointer steps and this block's order still differ). */
    quad[1].y = bar;
    quad[6].y = rest;
    quad[1].x = 512.0f;
    quad[0].y = bar;
    quad[2].x = 512.0f;
    quad[2].y = 0.0f;
    quad[3].x = 0.0f;
    quad[3].y = 0.0f;
    quad[4].x = 0.0f;
    quad[4].y = 448.0f;
    quad[5].x = 512.0f;
    quad[5].y = 448.0f;
    quad[0].x = 0.0f;
    quad[6].x = 512.0f;
    quad[7].x = 0.0f;
    quad[7].y = rest;
    RwRenderStateSet(rwRENDERSTATESHADEMODE, rwSHADEMODEFLAT);
    RwRenderStateSet(rwRENDERSTATEZTESTENABLE, 0);
    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, 0);
    RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, 1);
    RwRenderStateSet(rwRENDERSTATEFOGENABLE, 0);
    RwRenderStateSet(rwRENDERSTATETEXTURERASTER, 0);
    RwIm2DRenderPrimitive(5, quad, 4);
    RwIm2DRenderPrimitive(5, &quad[4], 4);
    RwRenderStateSet(rwRENDERSTATEZTESTENABLE, 1);
    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, 1);
    RwRenderStateSet(rwRENDERSTATEFOGENABLE, fog_enabled);
}

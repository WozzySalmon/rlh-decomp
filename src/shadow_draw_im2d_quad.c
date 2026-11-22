/* shadow_draw_im2d_quad 0x153200: byte for byte the original's (match_check.py: MATCH, 2026-11-21).
 * Fills four 2D vertices (corners x0,y0 to x1,y1 at depth z with reciprocal depth
 * rhw, white, uvs uv to uv + 1) and draws them as a triangle strip; returns 1. */
#include "shadow.h"

/* RenderWare's RwIm2DVertexSetIntRGBA macro (MACRO_START/MACRO_STOP);
 * nudge: the do-while(0) stops the scheduler hoisting the 255.0f/1.0f
 * constants and call arguments above the vertex stores. */
#define SET_RGBA(vert, r, g, b, a) do { \
    (vert).colour[0] = (float)(r);      \
    (vert).colour[1] = (float)(g);      \
    (vert).colour[2] = (float)(b);      \
    (vert).colour[3] = (float)(a);      \
} while (0)

int shadow_draw_im2d_quad(float x0, float y0, float x1, float y1, float z, float rhw, float uv)
{
    ShadowQuadVertex v[4];

    v[0].position.x = x0;
    v[0].position.y = y0;
    v[0].position.z = z;
    SET_RGBA(v[0], 255, 255, 255, 255);
    v[0].rhw = rhw;
    v[0].u = uv;
    v[0].v = uv;

    v[1].position.x = x0;
    v[1].position.y = y1;
    v[1].position.z = z;
    SET_RGBA(v[1], 255, 255, 255, 255);
    v[1].rhw = rhw;
    v[1].u = uv;
    v[1].v = uv + 1.0f;

    v[2].position.x = x1;
    v[2].position.y = y0;
    v[2].position.z = z;
    SET_RGBA(v[2], 255, 255, 255, 255);
    v[2].rhw = rhw;
    v[2].u = uv + 1.0f;
    v[2].v = uv;

    v[3].position.x = x1;
    v[3].position.y = y1;
    v[3].position.z = z;
    SET_RGBA(v[3], 255, 255, 255, 255);
    v[3].rhw = rhw;
    v[3].u = uv + 1.0f;
    v[3].v = uv + 1.0f;

    RwIm2DRenderPrimitive(4, v, 4);
    return 1;
}

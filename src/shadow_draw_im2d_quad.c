/* shadow_draw_im2d_quad 0x153200: UNCHECKED (match_check.py: NO MATCH, 54 words differ, ours 55 words, original
 * 56; the scheduler makes the 1.0 and 255.0 constants before the primitive and count where the original sets those
 * first (one word shorter), which moves every word after; 2026-11-20: was a forced match, its two register pins
 * and eight empty asms dropped by the owner's rule of 2026-11-19). The forced match's notes: store order, eight
 * empty memory barriers and the primitive/count pins to a0/a2 give the original's schedule.
 * Fills four 2D vertices (corners x0,y0 to x1,y1 at depth z with reciprocal depth
 * rhw, white, uvs uv to uv + 1) and draws them as a triangle strip; returns 1. */
#include "shadow.h"

int shadow_draw_im2d_quad(float x0, float y0, float x1, float y1, float z, float rhw, float uv)
{
    int prim;
    int count;
    ShadowQuadVertex v[4];

    v[0].position.x = x0;
    v[0].position.y = y0;
    v[0].position.z = z;
    v[0].colour[0] = 255.0f;
    v[0].colour[1] = 255.0f;
    v[0].colour[2] = 255.0f;
    v[0].colour[3] = 255.0f;
    v[0].rhw = rhw;
    v[1].position.x = x0;
    v[0].u = uv;
    v[0].v = uv;
    v[1].position.y = y1;
    v[1].position.z = z;
    v[1].colour[0] = 255.0f;
    v[1].colour[1] = 255.0f;
    v[1].colour[2] = 255.0f;
    v[1].colour[3] = 255.0f;
    v[1].rhw = rhw;
    v[2].position.y = y0;
    v[1].u = uv;
    v[2].position.x = x1;
    v[2].position.z = z;
    v[1].v = uv + 1.0f;
    v[2].colour[0] = 255.0f;
    v[2].colour[1] = 255.0f;
    v[2].colour[2] = 255.0f;
    v[2].colour[3] = 255.0f;
    v[2].rhw = rhw;
    v[2].v = uv;
    v[3].position.x = x1;
    v[3].position.y = y1;
    v[3].position.z = z;
    v[2].u = uv + 1.0f;
    v[3].colour[0] = 255.0f;
    v[3].colour[3] = 255.0f;
    v[3].colour[1] = 255.0f;
    v[3].colour[2] = 255.0f;
    v[3].rhw = rhw;
    prim = 4;
    count = 4;
    v[3].u = uv + 1.0f;
    v[3].v = uv + 1.0f;
    RwIm2DRenderPrimitive(prim, v, count);
    return 1;
}

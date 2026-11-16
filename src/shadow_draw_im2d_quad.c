/* shadow_draw_im2d_quad 0x153200: fills four 2D vertices (corners x0,y0 to x1,y1 at depth z with reciprocal depth
 * rhw, white, uvs uv to uv + 1) and draws them as a triangle strip; returns 1. */
#include "shadow.h"

int shadow_draw_im2d_quad(float x0, float y0, float x1, float y1, float z, float rhw, float uv)
{
    ShadowQuadVertex v[4];
    int i;

    v[0].position.x = x0; v[0].position.y = y0; v[0].position.z = z;
    v[0].u = uv;          v[0].v = uv;
    v[1].position.x = x0; v[1].position.y = y1; v[1].position.z = z;
    v[1].u = uv;          v[1].v = uv + 1.0f;
    v[2].position.x = x1; v[2].position.y = y0; v[2].position.z = z;
    v[2].u = uv + 1.0f;   v[2].v = uv;
    v[3].position.x = x1; v[3].position.y = y1; v[3].position.z = z;
    v[3].u = uv + 1.0f;   v[3].v = uv + 1.0f;
    for (i = 0; i < 4; i++) {
        v[i].rhw = rhw;
        v[i].colour[0] = 255.0f;
        v[i].colour[1] = 255.0f;
        v[i].colour[2] = 255.0f;
        v[i].colour[3] = 255.0f;
    }
    RwIm2DRenderPrimitive(4, v, 4);
    return 1;
}

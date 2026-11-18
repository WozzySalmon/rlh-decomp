/* screen_quad_draw_textured 0x1d1208: byte for byte the original's (match_check.py: MATCH, 2026-11-17, the first
 * call's arguments are pinned to a0/a1 and materialized before the corner loads by an empty asm use, with the
 * first y load pinned to f3).
 * Draws one textured quad as an immediate-mode primitive: four
 * vertices built on the stack, each from one corner position's x and y, the near screen z (a call per
 * corner), the engine's reciprocal near distance, and one corner uv; the 4-byte colour record becomes
 * four floats per vertex, white when none is given (0x410668). Sets the 2D render states (14, the
 * vertex alpha, off first and on again only when fog is enabled at the end; the texture state only
 * when a texture is given), brackets the primitive with gs_reg_set(1, 0) and (1, 1) and draws it as
 * primitive 5 (verified from the words; the states' roles inferred). */
#include "ui_draw.h"
#include "renderware.h"
#include "camera_scene.h"
#include "screen_sprite.h"

OWN(0x410618, int fog_enabled);

void screen_quad_draw_textured(int texture, RwV3d *p0, RwV3d *p1, RwV3d *p2, RwV3d *p3,
                               const unsigned char *colour, float u0, float v0, float u1, float v1)
{
    RwRGBA fallback;
    ShadowQuadVertex quad[4];
    const unsigned char *c;
    float rhw;
    register float y0 asm("$f3");
    register int shade asm("$4");
    register int flat asm("$5");

    fallback = screen_line_colour;
    rhw = 1.0f / ((RwCamera *)game_view)->near_plane;
    RwRenderStateSet(14, 0);

    /* The near z and the colour of all four corners first, then the rest (the original's order). */
    quad[0].position.z = RwIm2DGetNearScreenZ();
    quad[1].position.z = RwIm2DGetNearScreenZ();
    quad[2].position.z = RwIm2DGetNearScreenZ();
    quad[3].position.z = RwIm2DGetNearScreenZ();
    c = colour != 0 ? colour : (const unsigned char *)&fallback;
    quad[0].colour[0] = (float)c[0];
    quad[0].colour[1] = (float)c[1];
    quad[0].colour[2] = (float)c[2];
    quad[0].colour[3] = (float)c[3];
    quad[1].colour[0] = (float)c[0];
    quad[1].colour[1] = (float)c[1];
    quad[1].colour[2] = (float)c[2];
    quad[1].colour[3] = (float)c[3];
    quad[2].colour[0] = (float)c[0];
    quad[2].colour[1] = (float)c[1];
    quad[2].colour[2] = (float)c[2];
    quad[2].colour[3] = (float)c[3];
    quad[3].colour[0] = (float)c[0];
    quad[3].colour[1] = (float)c[1];
    quad[3].colour[2] = (float)c[2];
    quad[3].colour[3] = (float)c[3];
    quad[0].rhw = rhw;
    /* nudge: keeps the first RwRenderStateSet(7, 1)'s argument loads behind the colour stores, as the original has */
    asm volatile("" ::: "memory");
    shade = 7;
    flat = 1;
    /* nudge: materialize the first call's arguments before the corner loads */
    asm volatile("" : : "r"(shade), "r"(flat));
    quad[1].rhw = rhw;
    quad[2].rhw = rhw;
    quad[3].rhw = rhw;

    /* The corners in the packet's order: p2, p3, p1, p0 with uvs (u0, v1), (u1, v1), (u1, v0), (u0, v0). */
    quad[0].position.x = p2->x;
    /* nudge: the original uses f3 for the first y load */
    y0 = p2->y;
    quad[0].position.y = y0;
    quad[0].u = u0;
    quad[0].v = v1;
    quad[1].position.x = p3->x;
    quad[1].position.y = p3->y;
    quad[1].u = u1;
    quad[1].v = v1;
    quad[2].position.x = p1->x;
    quad[2].position.y = p1->y;
    quad[2].u = u1;
    quad[2].v = v0;
    quad[3].position.x = p0->x;
    quad[3].position.y = p0->y;
    quad[3].u = u0;
    quad[3].v = v0;

    RwRenderStateSet(shade, flat);
    RwRenderStateSet(6, 0);
    RwRenderStateSet(8, 0);
    RwRenderStateSet(12, 1);
    RwRenderStateSet(9, 2);
    if (texture != 0)
        do { RwRenderStateSet(1, texture); } while (0);   /* the do-while 8-aligns the else label, as the original has */
    else
        RwRenderStateSet(1, 0);
    gs_reg_set(1, 0);
    RwIm2DRenderPrimitive(5, quad, 4);
    RwRenderStateSet(6, 1);
    RwRenderStateSet(8, 1);
    gs_reg_set(1, 1);
    {
        register int fog asm("$3");   /* nudge: the original's fog flag load is v1 */
        fog = fog_enabled;
        if (fog)
            RwRenderStateSet(14, 1);
    }
}

/* screen_sprite_set 0x1d0f18: UNCHECKED (match_check.py: NO MATCH, 73 words differ, ours 135 words, original 139;
 * first at +0x5c). The original reaches each vertex x store through a fresh lui %hi + swc1 %lo, with base s1 and
 * scratch s0. Through the header's one array name cc1 keeps one high part live and folds three of those four
 * stores into the saved base. The 1 - inset values are computed once into locals, so the first call's delay slot,
 * vertex 0's colour stores and vertex 1's post-call stores are the original's words. From vertex 1's x store on,
 * the remaining gap is that base register and the store grouping that follows from it.
 * fills screen_sprite_vertices for a screen-space textured sprite of texture slot `slot` over the rectangle (x0,
 * y0) to (x1, y1): positions in pixels at the engine's near Z, reciprocal depth 1 / near distance of game_view,
 * white (255.0 in each colour float), and the uvs from the texture's raster size with a half-texel inset (u from
 * 0.5/width to 1 - 0.5/width, v the same with the height; the vertex (x0, y1) has the larger v). The four float
 * arguments of the declared prototype are not read (verified from the words: only a0-a3 and t0 are used). */
#include "screen.h"
#include "screen_sprite.h"
#include "bitmap.h"
#include "camera.h"
#include "renderware.h"

void screen_sprite_set(int slot, int x0, int y0, int x1, int y1, float u0, float v0, float u1, float v1)
{
    int rect[4];
    /* nudge: the original's two rectangle differences are `subu t0,t0,a2` (the height, $8) then
     * `subu a3,a3,a1` (the width, $7); the pins give both the registers and that order */
    register int w asm("$7");
    register int h asm("$8");
    char *raster;
    float half_u, half_v;
    float rhw;
    float omv;
    float omu;
    /* nudge: the original keeps the vertex the code fills in $16 (s0), the base of every other store */
    register ShadowQuadVertex *q asm("$16");

    w = x1 - x0;
    h = y1 - y0;
    rect[1] = y0;
    rect[3] = h;
    rect[2] = w;
    raster = *(char **)bitmap_slots[slot];
    rect[0] = x0;
    rhw = 1.0f / ((RwCamera *)game_view)->near_plane;
    half_v = 0.5f / (float)((RwRasterInfo *)raster)->height;
    half_u = 0.5f / (float)((RwRasterInfo *)raster)->width;
    omv = 1.0f - half_v;
    omu = 1.0f - half_u;
    q = &screen_sprite_vertices[0];
    q->position.x = (float)rect[0];
    q->position.y = (float)(rect[1] + rect[3]);
    q->position.z = RwIm2DGetNearScreenZ();
    q->rhw = rhw;
    q->u = half_u;
    q->v = omv;
    asm volatile("" ::: "memory");      /* nudge: the original's colour stores of vertex 0 follow its u/v stores */
    q->colour[0] = 255.0f;
    q->colour[1] = 255.0f;
    q->colour[2] = 255.0f;
    q->colour[3] = 255.0f;
    q = &screen_sprite_vertices[1];
    asm volatile("" ::: "memory");      /* nudge: each vertex's stores stay one group, as the original's do */
    screen_sprite_vertices[1].position.x = (float)(rect[0] + rect[2]);
    q->position.y = (float)(rect[1] + rect[3]);
    q->position.z = RwIm2DGetNearScreenZ();
    q->v = omv;
    q->rhw = rhw;
    q->u = omu;
    q->colour[0] = 255.0f;
    q->colour[3] = 255.0f;
    q->colour[1] = 255.0f;
    /* nudge: keep vertex 1's last colour store after its other colour stores */
    asm volatile("" ::: "memory");
    q->colour[2] = 255.0f;
    q = &screen_sprite_vertices[2];
    asm volatile("" ::: "memory");      /* nudge: vertex 2's stores stay one group, as the original's do */
    screen_sprite_vertices[2].position.x = (float)(rect[0] + rect[2]);
    q->position.y = (float)rect[1];
    q->position.z = RwIm2DGetNearScreenZ();
    q->u = omu;
    q->rhw = rhw;
    q->v = half_v;
    q->colour[0] = 255.0f;
    q->colour[3] = 255.0f;
    q->colour[1] = 255.0f;
    q->colour[2] = 255.0f;
    q = &screen_sprite_vertices[3];
    asm volatile("" ::: "memory");      /* nudge: vertex 3's stores stay one group, as the original's do */
    screen_sprite_vertices[3].position.x = (float)rect[0];
    q->position.y = (float)rect[1];
    q->position.z = RwIm2DGetNearScreenZ();
    q->rhw = rhw;
    q->u = half_u;
    q->v = half_v;
    q->colour[0] = 255.0f;
    q->colour[3] = 255.0f;
    q->colour[1] = 255.0f;
    q->colour[2] = 255.0f;
}

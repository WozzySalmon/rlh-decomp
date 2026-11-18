/* screen_sprite_set 0x1d0f18: UNCHECKED (match_check.py: NO MATCH, 91 words differ, ours 135 words, original 139;
 * the four vertex x stores, which the original reaches with a fresh lui %hi + swc1 %lo per vertex where ours folds
 * them into the one live base pointer (3 of the 4 words), and the schedule and store grouping from the second
 * vertex's x store on. Everything up to +0x5c, the rectangle differences and their casts included, is now the
 * original's words).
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
    float half_u, half_v, rhw;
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
    q = &screen_sprite_vertices[0];
    q->position.x = (float)rect[0];
    q->position.y = (float)(rect[1] + rect[3]);
    q->position.z = RwIm2DGetNearScreenZ();
    q->rhw = rhw;
    q->u = half_u;
    q->v = 1.0f - half_v;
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
    q->v = 1.0f - half_v;
    q->rhw = rhw;
    q->u = 1.0f - half_u;
    q->colour[0] = 255.0f;
    q->colour[3] = 255.0f;
    q->colour[1] = 255.0f;
    q->colour[2] = 255.0f;
    q = &screen_sprite_vertices[2];
    asm volatile("" ::: "memory");      /* nudge: as above */
    screen_sprite_vertices[2].position.x = (float)(rect[0] + rect[2]);
    q->position.y = (float)rect[1];
    q->position.z = RwIm2DGetNearScreenZ();
    q->u = 1.0f - half_u;
    q->rhw = rhw;
    q->v = half_v;
    q->colour[0] = 255.0f;
    q->colour[3] = 255.0f;
    q->colour[1] = 255.0f;
    q->colour[2] = 255.0f;
    q = &screen_sprite_vertices[3];
    asm volatile("" ::: "memory");      /* nudge: as above */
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

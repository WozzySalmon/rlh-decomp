/* screen_sprite_set 0x1d0f18: UNCHECKED (match_check.py: NO MATCH, 118 words differ, ours 136 words, original 139; the four vertex x stores, which the original reaches with a fresh lui %hi + swc1 %lo per vertex where ours folds them into the live base pointer, and the schedule of the early casts and rectangle sums).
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
    char *raster;
    float half_u, half_v, rhw;
    ShadowQuadVertex *q;

    rect[0] = x0;
    rect[1] = y0;
    rect[3] = y1 - y0;
    rect[2] = x1 - x0;
    raster = *(char **)bitmap_slots[slot];
    half_v = 0.5f / (float)((RwRasterInfo *)raster)->height;
    half_u = 0.5f / (float)((RwRasterInfo *)raster)->width;
    rhw = 1.0f / ((RwCamera *)game_view)->near_plane;
    q = &screen_sprite_vertices[0];
    q->position.x = (float)rect[0];
    q->position.y = (float)(rect[1] + rect[3]);
    q->position.z = RwIm2DGetNearScreenZ();
    q->rhw = rhw;
    q->u = half_u;
    q->v = 1.0f - half_v;
    q->colour[0] = 255.0f;
    q->colour[1] = 255.0f;
    q->colour[2] = 255.0f;
    q->colour[3] = 255.0f;
    q = &screen_sprite_vertices[1];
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

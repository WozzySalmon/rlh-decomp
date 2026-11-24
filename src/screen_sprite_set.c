/* screen_sprite_set 0x1d0f18: byte for byte the original's (match_check.py: MATCH, 2026-11-24).
 * Fills screen_sprite_vertices for a screen-space textured sprite of texture slot `slot` over the rectangle
 * (x0, y0) to (x1, y1): positions in pixels at the engine's near Z, reciprocal depth 1 / near distance of
 * game_view, white (255.0 in each colour float), and the uvs from the texture's raster size with a half-texel
 * inset (u from 0.5/width to 1 - 0.5/width, v the same with the height; the vertex (x0, y1) has the larger v).
 * The four float arguments of the declared prototype are not read (verified from the words: only a0-a3 and t0
 * are used). */
#include "screen.h"
#include "screen_sprite.h"
#include "bitmap.h"
#include "camera.h"
#include "renderware.h"

/* nudge: RenderWare's RwIm2DVertexSet* macros take &vertex (giving (&screen_sprite_vertices[k])->field)
 * and RwIm2DVertexSetIntRGBA wraps its four colour stores in do/while(0), keeping each vertex's stores
 * grouped and each vertex's x store on its own lui + swc1. */
#define SET_X(vert, val) (vert)->position.x = (val)
#define SET_Y(vert, val) (vert)->position.y = (val)
#define SET_Z(vert, val) (vert)->position.z = (val)
#define SET_RHW(vert, val) (vert)->rhw = (val)
#define SET_U(vert, val) (vert)->u = (val)
#define SET_V(vert, val) (vert)->v = (val)
#define SET_RGBA(vert) do { \
    (vert)->colour[0] = 255.0f; \
    (vert)->colour[1] = 255.0f; \
    (vert)->colour[2] = 255.0f; \
    (vert)->colour[3] = 255.0f; \
} while (0)

void screen_sprite_set(int slot, int x0, int y0, int x1, int y1, float u0, float v0, float u1, float v1)
{
    int rect[4];
    int h, w;
    char *raster;
    float half_v, half_u;
    float rhw;
    float omv, omu;

    raster = *(char **)bitmap_slots[slot];
    h = y1 - y0;
    w = x1 - x0;
    rect[0] = x0;
    rect[1] = y0;
    rect[2] = w;
    rect[3] = h;
    half_v = 0.5f / (float)((RwRasterInfo *)raster)->height;
    half_u = 0.5f / (float)((RwRasterInfo *)raster)->width;
    rhw = 1.0f / ((RwCamera *)game_view)->near_plane;
    omv = 1.0f - half_v;
    omu = 1.0f - half_u;

    SET_X(&screen_sprite_vertices[0], (float)rect[0]);
    SET_Y(&screen_sprite_vertices[0], (float)(rect[1] + rect[3]));
    SET_Z(&screen_sprite_vertices[0], RwIm2DGetNearScreenZ());
    SET_RHW(&screen_sprite_vertices[0], rhw);
    SET_U(&screen_sprite_vertices[0], half_u);
    SET_V(&screen_sprite_vertices[0], omv);
    SET_RGBA(&screen_sprite_vertices[0]);

    SET_X(&screen_sprite_vertices[1], (float)(rect[0] + rect[2]));
    SET_Y(&screen_sprite_vertices[1], (float)(rect[1] + rect[3]));
    SET_Z(&screen_sprite_vertices[1], RwIm2DGetNearScreenZ());
    SET_V(&screen_sprite_vertices[1], omv);
    SET_RHW(&screen_sprite_vertices[1], rhw);
    SET_U(&screen_sprite_vertices[1], omu);
    SET_RGBA(&screen_sprite_vertices[1]);

    SET_X(&screen_sprite_vertices[2], (float)(rect[0] + rect[2]));
    SET_Y(&screen_sprite_vertices[2], (float)rect[1]);
    SET_Z(&screen_sprite_vertices[2], RwIm2DGetNearScreenZ());
    SET_U(&screen_sprite_vertices[2], omu);
    SET_RHW(&screen_sprite_vertices[2], rhw);
    SET_V(&screen_sprite_vertices[2], half_v);
    SET_RGBA(&screen_sprite_vertices[2]);

    SET_X(&screen_sprite_vertices[3], (float)rect[0]);
    SET_Y(&screen_sprite_vertices[3], (float)rect[1]);
    SET_Z(&screen_sprite_vertices[3], RwIm2DGetNearScreenZ());
    SET_RHW(&screen_sprite_vertices[3], rhw);
    SET_U(&screen_sprite_vertices[3], half_u);
    SET_V(&screen_sprite_vertices[3], half_v);
    SET_RGBA(&screen_sprite_vertices[3]);
}

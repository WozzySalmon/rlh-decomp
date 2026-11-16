/* screen_rect_draw 0x1d1600: byte for byte the original's (match_check.py: MATCH, 2026-11-13, written).
 * Draws one screen rectangle (x0, y0) to (x1, y1) in pixels, with the uvs and a colour record, as a quad from four
 * corner points (z 0): the texture is bitmap slot `texture` when that is above 0, else none (verified from the
 * words). The corners are built twice in the frame (a first array, then a copy of it that the call reads, in the
 * order (x0, y0), (x1, y0), (x0, y1), (x1, y1)), and a four-nop count-down delay loop runs between the setup and
 * the stores (inferred: a delay; its asm nops are not the original's instructions pasted, as
 * creature_type_records_init's). */
#include "ui_draw.h"
#include "bitmap.h"

typedef struct RectPoint {
    float x, y, z;
    float unused;                /* the fourth float of each 16-byte slot; never written (verified) */
} RectPoint;

void screen_rect_draw(int texture, int x0, int y0, int x1, int y1,
                      float u0, float v0, float u1, float v1, const void *colour)
{
    RectPoint corner[4];
    RectPoint point[4];
    int *raster = 0;
    float fx0, fy0, fx1, fy1;
    int i;

    if (texture > 0)
        raster = (int *)bitmap_slots[texture];
    fx0 = (float)x0;
    fy0 = (float)y0;
    fx1 = (float)x1;
    fy1 = (float)y1;
    i = 3;
    do {
        i--;
        asm volatile("nop");
        asm volatile("nop");
        asm volatile("nop");
        asm volatile("nop");
    } while (i != -1);
    corner[0].x = fx0;
    corner[0].y = fy0;
    corner[0].z = 0.0f;
    corner[1].x = fx1;
    corner[1].y = fy0;
    corner[1].z = 0.0f;
    corner[2].x = fx0;
    corner[2].y = fy1;
    corner[2].z = 0.0f;
    corner[3].x = fx1;
    corner[3].y = fy1;
    corner[3].z = 0.0f;
    point[0].x = corner[0].x;
    point[0].y = corner[0].y;
    point[0].z = corner[0].z;
    point[1].x = corner[1].x;
    point[1].y = corner[1].y;
    point[1].z = corner[1].z;
    point[2].x = corner[2].x;
    point[2].y = corner[2].y;
    point[2].z = corner[2].z;
    point[3].x = corner[3].x;
    point[3].y = corner[3].y;
    point[3].z = corner[3].z;
    screen_quad_draw_points(raster, (RwV3d *)&point[0], (RwV3d *)&point[1], (RwV3d *)&point[2], (RwV3d *)&point[3],
                            (const unsigned char *)colour, u0, v0, u1, v1);
}

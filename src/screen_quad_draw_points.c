/* screen_quad_draw_points 0x1d1568: byte for byte the original's (match_check.py: MATCH, 2026-11-13, written).
 * Copies the x, y and z of four corner points into a 16-byte-stride frame array and draws them as one quad with
 * screen_quad_draw_textured; the texture is the raster (first word) of the texture it is given, or 0 when it gets
 * none, and the colour and the four uv floats pass through in the registers they came in (verified from the words;
 * the pass-through reading inferred from the callee's prototype). */
#include "ui_draw.h"

typedef struct QuadPoint {
    float x, y, z;
    float unused;                /* the fourth float of each 16-byte slot; never written (verified) */
} QuadPoint;

void screen_quad_draw_points(int *texture, RwV3d *p0, RwV3d *p1, RwV3d *p2, RwV3d *p3, const unsigned char *colour,
                             float u0, float v0, float u1, float v1)
{
    QuadPoint q[4];
    int raster = 0;

    q[0].x = p0->x;
    q[0].y = p0->y;
    q[0].z = p0->z;
    q[1].x = p1->x;
    q[1].y = p1->y;
    q[1].z = p1->z;
    q[2].x = p2->x;
    q[2].y = p2->y;
    q[2].z = p2->z;
    q[3].x = p3->x;
    q[3].y = p3->y;
    q[3].z = p3->z;
    if (texture != 0)
        raster = *texture;
    screen_quad_draw_textured(raster, (RwV3d *)&q[0], (RwV3d *)&q[1], (RwV3d *)&q[2], (RwV3d *)&q[3], colour, u0, v0, u1, v1);
}

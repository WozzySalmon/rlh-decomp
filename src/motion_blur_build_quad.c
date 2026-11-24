/* motion_blur_build_quad 0x1ba120: byte for byte the original's (match_check.py: MATCH, 2026-11-23).
 * Fills the four vertices of the blur quad (motion_blur_quad) for the sub-raster rect (x, y, width, height):
 * corners (0,0), (0,h), (w,h), (w,0); z from RwIm2DGetNearScreenZ; the camera near plane and its inverse;
 * texture coordinates u, v = (corner + 0.5) / raster size; colour 255.0 each channel. */
#include "screenfx.h"
#include "renderware.h"

#define VIEW_NEAR(view) (((RwCamera *)(view))->near_plane)

/* RenderWare RwIm2DVertexSet* macro shapes (MACRO_START / MACRO_STOP).
 * nudge: do-while(0) on SET_X, SET_Y, SET_RGBA and the vertex 1..3 blocks
 * keeps each vertex's x store independent of s0/s1 and weights width/height
 * into $f24/$f23 ahead of u_left/$f25 and v_bottom/$f26. */
#define SET_X(vert, val) do { (vert)->x = (val); } while (0)
#define SET_Y(vert, val) do { (vert)->y = (val); } while (0)
#define SET_RGBA(vert, r, g, b, a) do { \
    (vert)->colour[0] = (float)(r); \
    (vert)->colour[1] = (float)(g); \
    (vert)->colour[2] = (float)(b); \
    (vert)->colour[3] = (float)(a); \
} while (0)

void motion_blur_build_quad(void *view, const int *rect)
{
    MotionBlurVertex *v;
    RwRaster *raster = motion_blur.raster;
    float width = (float)rect[2];
    float height = (float)rect[3];
    unsigned int raster_width = raster->width;
    unsigned int raster_height = raster->height;
    float u_right = (width + 0.5f) / (float)raster_width;
    float v_bottom = (height + 0.5f) / (float)raster_height;
    float u_left = 0.5f / (float)raster_width;
    float v_top = 0.5f / (float)raster_height;

    v = &motion_blur_quad[0];
    v->x = 0.0f;
    v->y = 0.0f;
    v->z = RwIm2DGetNearScreenZ();
    v->near_plane = VIEW_NEAR(view);
    v->inverse_near = 1.0f / VIEW_NEAR(view);
    v->u = u_left;
    v->v = v_top;
    SET_RGBA(v, 255, 255, 255, 255);

    do {
        MotionBlurVertex *v1 = &motion_blur_quad[1];
        SET_X(v1, 0.0f);
        SET_Y(v1, height);
        v1->z = RwIm2DGetNearScreenZ();
        v1->near_plane = VIEW_NEAR(view);
        v1->inverse_near = 1.0f / VIEW_NEAR(view);
        v1->u = u_left;
        v1->v = v_bottom;
        SET_RGBA(v1, 255, 255, 255, 255);
    } while (0);

    do {
        MotionBlurVertex *v2 = &motion_blur_quad[2];
        SET_X(v2, width);
        SET_Y(v2, height);
        v2->z = RwIm2DGetNearScreenZ();
        v2->near_plane = VIEW_NEAR(view);
        v2->inverse_near = 1.0f / VIEW_NEAR(view);
        v2->u = u_right;
        v2->v = v_bottom;
        SET_RGBA(v2, 255, 255, 255, 255);
    } while (0);

    do {
        MotionBlurVertex *v3 = &motion_blur_quad[3];
        SET_X(v3, width);
        SET_Y(v3, 0.0f);
        v3->z = RwIm2DGetNearScreenZ();
        v3->near_plane = VIEW_NEAR(view);
        v3->inverse_near = 1.0f / VIEW_NEAR(view);
        v3->u = u_right;
        v3->v = v_top;
        SET_RGBA(v3, 255, 255, 255, 255);
    } while (0);
}

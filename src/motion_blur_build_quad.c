/* motion_blur_build_quad 0x1ba120: UNCHECKED (match_check.py: NO MATCH, 88 words differ, ours 171 words, original
 * 175; the float registers: the original keeps the quad's width in $f24 and 0.5/raster width in $f25, ours the
 * reverse, and it keeps the quad's base in s1 with each vertex pointer derived from it (ours: s0 then s1 = s0 +
 * 64), loading the 255.0 constant after vertex 0's stores; the vertex x fields are stored absolutely (lui +
 * offset) and the others through the pointer in the original, and ours folds both to the pointer; about 8 variants
 * tried (declaration order, a base pointer variable, store order)).
 * Fills the four vertices of the blur's full-screen quad (motion_blur_quad) for the sub-raster rect (x, y, width, height): corners (0,0), (0,h), (w,h), (w,0); z from RwIm2DGetNearScreenZ; the camera's near plane, RwCamera.near_plane, and its inverse; texture coordinates u, v = (corner + 0.5) / raster size, a half-texel offset (0.5 / size at the origin side); colour 255.0 each channel (verified from the words, field roles inferred). The raster's width and height convert as unsigned (verified: the bltz fix-ups). */
#include "screenfx.h"
#include "renderware.h"

#define VIEW_NEAR(view) (((RwCamera *)(view))->near_plane)

void motion_blur_build_quad(void *view, const int *rect)
{
    MotionBlurVertex *vertex;
    RwRaster *raster = motion_blur.raster;
    float width = (float)rect[2];
    float height = (float)rect[3];
    unsigned int raster_width = raster->width;
    unsigned int raster_height = raster->height;
    float u_right = (width + 0.5f) / (float)raster_width;
    float v_bottom = (height + 0.5f) / (float)raster_height;
    float u_left = 0.5f / (float)raster_width;
    float v_top = 0.5f / (float)raster_height;

    motion_blur_quad[0].x = 0;
    vertex = &motion_blur_quad[0];
    vertex->y = 0;
    vertex->z = RwIm2DGetNearScreenZ();
    vertex->near_plane = VIEW_NEAR(view);
    vertex->u = u_left;
    vertex->v = v_top;
    vertex->inverse_near = 1.0f / VIEW_NEAR(view);
    vertex->colour[0] = 255.0f;
    vertex->colour[1] = 255.0f;
    vertex->colour[2] = 255.0f;
    vertex->colour[3] = 255.0f;

    motion_blur_quad[1].x = 0;
    vertex = &motion_blur_quad[1];
    vertex->y = height;
    vertex->z = RwIm2DGetNearScreenZ();
    vertex->near_plane = VIEW_NEAR(view);
    vertex->u = u_left;
    vertex->v = v_bottom;
    vertex->inverse_near = 1.0f / VIEW_NEAR(view);
    vertex->colour[0] = 255.0f;
    vertex->colour[3] = 255.0f;
    vertex->colour[1] = 255.0f;
    vertex->colour[2] = 255.0f;

    motion_blur_quad[2].x = width;
    vertex = &motion_blur_quad[2];
    vertex->y = height;
    vertex->z = RwIm2DGetNearScreenZ();
    vertex->near_plane = VIEW_NEAR(view);
    vertex->u = u_right;
    vertex->v = v_bottom;
    vertex->inverse_near = 1.0f / VIEW_NEAR(view);
    vertex->colour[0] = 255.0f;
    vertex->colour[3] = 255.0f;
    vertex->colour[1] = 255.0f;
    vertex->colour[2] = 255.0f;

    motion_blur_quad[3].x = width;
    vertex = &motion_blur_quad[3];
    vertex->y = 0;
    vertex->z = RwIm2DGetNearScreenZ();
    vertex->near_plane = VIEW_NEAR(view);
    vertex->u = u_right;
    vertex->v = v_top;
    vertex->inverse_near = 1.0f / VIEW_NEAR(view);
    vertex->colour[0] = 255.0f;
    vertex->colour[3] = 255.0f;
    vertex->colour[1] = 255.0f;
    vertex->colour[2] = 255.0f;
}

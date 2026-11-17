/* motion_blur_build_quad 0x1ba120: UNCHECKED (match_check.py: NO MATCH, 54 words differ, ours 175 words, original
 * 175; the quad base and derived vertex pointers ping-pong through s0/s1, and the x stores fold into those
 * pointers).
 * Fills the four vertices of the blur's full-screen quad (motion_blur_quad) for the sub-raster rect (x, y, width, height): corners (0,0), (0,h), (w,h), (w,0); z from RwIm2DGetNearScreenZ; the camera's near plane, RwCamera.near_plane, and its inverse; texture coordinates u, v = (corner + 0.5) / raster size, a half-texel offset (0.5 / size at the origin side); colour 255.0 each channel (verified from the words, field roles inferred). The raster's width and height convert as unsigned (verified: the bltz fix-ups). */
#include "screenfx.h"
#include "renderware.h"

#define VIEW_NEAR(view) (((RwCamera *)(view))->near_plane)

void motion_blur_build_quad(void *view, const int *rect)
{
    MotionBlurVertex *vertex;
    float white;
    register MotionBlurVertex *xp asm("$16"); /* nudge: x-store address */
    RwRaster *raster = motion_blur.raster;
    float width = (float)rect[2];
    float height = (float)rect[3];
    unsigned int raster_width = raster->width;
    unsigned int raster_height = raster->height;
    float u_right = (width + 0.5f) / (float)raster_width;
    float v_bottom = (height + 0.5f) / (float)raster_height;
    float u_left = 0.5f / (float)raster_width;
    float v_top = 0.5f / (float)raster_height;

    vertex = &motion_blur_quad[0];
    xp = motion_blur_quad + 0;
    xp[0].x = 0;
    asm("" : "=r"(vertex) : "0"(vertex), "f"(v_top)); /* nudge: v_top division before y store */
    vertex->y = 0;
    vertex->z = RwIm2DGetNearScreenZ();
    vertex->near_plane = VIEW_NEAR(view);
    asm volatile("" ::: "memory"); /* nudge: near_plane store precedes texture stores */
    vertex->u = u_left;
    { float inv = 1.0f / VIEW_NEAR(view);
       vertex->v = v_top;
       vertex->inverse_near = inv;
       white = 255.0f;
       asm volatile("" : "=f"(white) : "0"(white), "f"(inv)); /* nudge: white after inverse */ }
    vertex->colour[0] = white;
    vertex->colour[1] = white;
    vertex->colour[2] = white;
    asm volatile("" ::: "memory"); /* nudge: alpha store last */
    vertex->colour[3] = white;
    asm volatile("" ::: "memory"); /* nudge: keep the next vertex address local */

    vertex = &motion_blur_quad[1];
    xp = motion_blur_quad + 1;
    xp[0].x = 0;
    vertex->y = height;
    vertex->z = RwIm2DGetNearScreenZ();
    vertex->near_plane = VIEW_NEAR(view);
    asm volatile("" ::: "memory"); /* nudge: near_plane store precedes texture stores */
    vertex->u = u_left;
    { float inv = 1.0f / VIEW_NEAR(view);
       vertex->v = v_bottom;
       vertex->inverse_near = inv; }
    vertex->colour[0] = white;
    vertex->colour[3] = white;
    asm volatile("" ::: "memory"); /* nudge: keep the next vertex address local */
    vertex->colour[1] = white;
    vertex->colour[2] = white;

    vertex = &motion_blur_quad[2];
    xp = motion_blur_quad + 2;
    xp[0].x = width;
    vertex->y = height;
    vertex->z = RwIm2DGetNearScreenZ();
    vertex->near_plane = VIEW_NEAR(view);
    asm volatile("" ::: "memory"); /* nudge: near_plane store precedes texture stores */
    vertex->u = u_right;
    { float inv = 1.0f / VIEW_NEAR(view);
       vertex->v = v_bottom;
       vertex->inverse_near = inv; }
    vertex->colour[0] = white;
    vertex->colour[3] = white;
    asm volatile("" ::: "memory"); /* nudge: keep the next vertex address local */
    vertex->colour[1] = white;
    vertex->colour[2] = white;

    xp = motion_blur_quad + 3;
    xp[0].x = width;
    vertex = &motion_blur_quad[3];
    vertex->y = 0;
    vertex->z = RwIm2DGetNearScreenZ();
    vertex->near_plane = VIEW_NEAR(view);
    asm volatile("" ::: "memory"); /* nudge: near_plane store precedes texture stores */
    vertex->u = u_right;
    { float inv = 1.0f / VIEW_NEAR(view);
       vertex->v = v_top;
       vertex->inverse_near = inv; }
    vertex->colour[0] = white;
    vertex->colour[3] = white;
    asm volatile("" ::: "memory"); /* nudge: keep the next vertex address local */
    vertex->colour[1] = white;
    vertex->colour[2] = white;
}

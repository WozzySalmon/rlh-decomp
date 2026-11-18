/* motion_blur_build_quad 0x1ba120: UNCHECKED (match_check.py: NO MATCH, 47 words differ, ours 175 words, original
 * 175; the quad base and derived vertex pointers ping-pong through s0/s1, the x stores fold into those pointers,
 * and the inverse division and colour store order differ).
 * Fills the four vertices of the blur quad (motion_blur_quad) for the sub-raster rect (x, y, width, height):
 * corners (0,0), (0,h), (w,h), (w,0); z from RwIm2DGetNearScreenZ; the camera near plane and its inverse;
 * texture coordinates u, v = (corner + 0.5) / raster size; colour 255.0 each channel. */
#include "screenfx.h"
#include "renderware.h"

#define VIEW_NEAR(view) (((RwCamera *)(view))->near_plane)

void motion_blur_build_quad(void *view, const int *rect)
{
    MotionBlurVertex *vertex;
    register MotionBlurVertex *xp asm("$16"); /* nudge: x-store address */
    float white, near2, inv;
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
    vertex->u = u_left;
    vertex->y = 0;
    vertex->z = RwIm2DGetNearScreenZ();
    near2 = VIEW_NEAR(view); /* nudge: inverse in f1 */
    asm volatile("" ::: "memory"); /* nudge: a fence; the stores on each side keep their side (placed by measurement) */
    inv = 1.0f / near2;
    vertex->near_plane = VIEW_NEAR(view);
    vertex->v = v_top;
    white = 255.0f;
    asm volatile("" : "=f"(white) : "0"(white), "f"(inv)); /* nudge: white after the inverse */
    vertex->inverse_near = inv;
    vertex->colour[0] = white;
    vertex->colour[1] = white;
    vertex->colour[2] = white;
    asm("" : "=r"(vertex) : "0"(vertex), "f"(v_top)); /* nudge: the vertex pointer depends on v_top here (placed by measurement) */
    vertex->colour[3] = white;

    vertex = &motion_blur_quad[1];
    xp = motion_blur_quad + 1;
    asm volatile("" ::: "memory"); /* nudge: a fence; the stores on each side keep their side (placed by measurement) */
    vertex->v = v_bottom;
    vertex->colour[2] = white;
    vertex->z = RwIm2DGetNearScreenZ();
    vertex->near_plane = VIEW_NEAR(view);
    asm("" : "=r"(vertex) : "0"(vertex), "f"(v_top)); /* nudge: the vertex pointer depends on v_top here (placed by measurement) */
    near2 = VIEW_NEAR(view); /* nudge: inverse in f1 */
    xp[0].x = 0;
    vertex->colour[3] = white;
    inv = 1.0f / near2;
    vertex->colour[1] = white;
    vertex->u = u_left;
    vertex->inverse_near = inv;
    vertex->y = height;
    vertex->colour[0] = white;

    vertex = &motion_blur_quad[2];
    xp = motion_blur_quad + 2;
    vertex->colour[3] = white;
    vertex->colour[0] = white;
    vertex->z = RwIm2DGetNearScreenZ();
    vertex->near_plane = VIEW_NEAR(view);
    near2 = VIEW_NEAR(view); /* nudge: inverse in f1 */
    vertex->colour[2] = white;
    vertex->v = v_bottom;
    inv = 1.0f / near2;
    xp[0].x = width;
    vertex->u = u_right;
    vertex->colour[1] = white;
    vertex->y = height;
    asm volatile("" ::: "memory"); /* nudge: a fence; the stores on each side keep their side (placed by measurement) */
    vertex->inverse_near = inv;

    xp = motion_blur_quad + 3;
    vertex = &motion_blur_quad[3];
    vertex->v = v_top;
    vertex->y = 0;
    vertex->z = RwIm2DGetNearScreenZ();
    vertex->near_plane = VIEW_NEAR(view);
    near2 = VIEW_NEAR(view); /* nudge: inverse in f1 */
    inv = 1.0f / near2;
    vertex->u = u_right;
    vertex->inverse_near = inv;
    xp[0].x = width;
    vertex->colour[3] = white;
    vertex->colour[1] = white;
    vertex->colour[2] = white;
    vertex->colour[0] = white;
    asm volatile("" ::: "memory"); /* nudge: a fence; the stores on each side keep their side (placed by measurement) */
}

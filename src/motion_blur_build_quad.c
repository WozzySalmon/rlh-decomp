/* motion_blur_build_quad 0x1ba120: UNCHECKED (match_check.py: NO MATCH, 39 words differ, ours 175 words, original
 * 175; the four x stores: cse folds the array's address into the live base pointer, so only the first gets its own
 * lui; the vertex pointer lands in s1 where the original has s0 (stores differ only in the base register); and
 * block 0's u store, second near-plane read and inverse store sit 1 to 4 words out of place).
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
    float white;
    float nr0;
    register float nr1 asm("$f1"); /* nudge: second inverse in f1 */
    float nr2, nr3;
    float iv0, iv1, iv2, iv3;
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
    vertex->near_plane = VIEW_NEAR(view);
    nr0 = VIEW_NEAR(view); /* first inverse read */
    asm volatile("" ::: "memory"); /* nudge: a fence; stores stay on their measured side */
    iv0 = 1.0f / nr0;
    vertex->v = v_top;
    white = 255.0f;
    asm volatile("" : "=f"(white) : "0"(white), "f"(iv0)); /* nudge: white after the first inverse */
    vertex->inverse_near = iv0;
    vertex->colour[0] = white;
    vertex->colour[1] = white;
    vertex->colour[2] = white;
    asm("" : "=r"(vertex) : "0"(vertex), "f"(v_top)); /* nudge: vertex copy after the v_top division */
    vertex->colour[3] = white;
    vertex = &motion_blur_quad[1];
    xp = motion_blur_quad + 1;
    asm volatile("" ::: "memory"); /* nudge: a fence; stores stay on their measured side */
    vertex->v = v_bottom;
    vertex->colour[2] = white;
    vertex->z = RwIm2DGetNearScreenZ();
    vertex->near_plane = VIEW_NEAR(view);
    nr1 = VIEW_NEAR(view); /* nudge: inverse in f1 */
    xp[0].x = 0;
    vertex->colour[3] = white;
    iv1 = 1.0f / nr1;
    vertex->colour[1] = white;
    vertex->u = u_left;
    vertex->inverse_near = iv1;
    vertex->y = height;
    vertex->colour[0] = white;
    vertex = &motion_blur_quad[2];
    xp = motion_blur_quad + 2;
    vertex->colour[3] = white;
    vertex->colour[0] = white;
    vertex->z = RwIm2DGetNearScreenZ();
    vertex->near_plane = VIEW_NEAR(view);
    nr2 = VIEW_NEAR(view); /* third inverse read */
    vertex->colour[2] = white;
    vertex->v = v_bottom;
    iv2 = 1.0f / nr2;
    xp[0].x = width;
    vertex->u = u_right;
    vertex->colour[1] = white;
    vertex->y = height;
    asm volatile("" ::: "memory"); /* nudge: a fence; stores stay on their measured side */
    vertex->inverse_near = iv2;
    xp = motion_blur_quad + 3;
    vertex = &motion_blur_quad[3];
    vertex->v = v_top;
    vertex->y = 0;
    vertex->z = RwIm2DGetNearScreenZ();
    vertex->near_plane = VIEW_NEAR(view);
    nr3 = VIEW_NEAR(view); /* fourth inverse read */
    iv3 = 1.0f / nr3;
    vertex->u = u_right;
    vertex->inverse_near = iv3;
    xp[0].x = width;
    vertex->colour[3] = white;
    vertex->colour[1] = white;
    vertex->colour[2] = white;
    vertex->colour[0] = white;
    asm volatile("" ::: "memory"); /* nudge: a fence; stores stay on their measured side */
}

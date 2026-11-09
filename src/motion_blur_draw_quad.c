/* motion_blur_draw_quad 0x1ba3e0: UNCHECKED (match_check.py: NO MATCH, 131 words differ, ours 142 words, original 148; the original stores the packed colour to the stack and re-reads its four bytes (`lbu`) for every vertex, with the vertex pointers `s0 + 64/128/192` and the base in s0; ours reads each byte once and keeps it in a register (GCC does not see the float stores as possibly aliasing the colour); float-pointer stores through a char view reload them but change the rest; 4 shapes tried).
 * Colours the four vertices with the packed colour's bytes (as 0..255 floats), then draws the quad twice with indexed triangles: first with render state 9 on, 14/6/8 off, the raster bound (state 1), 12 on and blend modes 5/6 (states 10/11); after it 14 off, 6 and 8 on, no raster, 12 off, the same blend modes (verified from the calls; the states' names are open). */
#include "screenfx.h"
#include "renderware.h"

void motion_blur_draw_quad(int raster, MotionBlurColour colour)
{
    MotionBlurVertex *vertex = motion_blur_quad;

    vertex->colour[0] = colour.red;
    vertex->colour[1] = colour.green;
    vertex->colour[2] = colour.blue;
    vertex->colour[3] = colour.alpha;
    vertex = &motion_blur_quad[1];
    vertex->colour[0] = colour.red;
    vertex->colour[1] = colour.green;
    vertex->colour[2] = colour.blue;
    vertex->colour[3] = colour.alpha;
    vertex = &motion_blur_quad[2];
    vertex->colour[0] = colour.red;
    vertex->colour[1] = colour.green;
    vertex->colour[2] = colour.blue;
    vertex->colour[3] = colour.alpha;
    vertex = &motion_blur_quad[3];
    vertex->colour[0] = colour.red;
    vertex->colour[1] = colour.green;
    vertex->colour[2] = colour.blue;
    vertex->colour[3] = colour.alpha;
    RwRenderStateSet(9, 1);
    RwRenderStateSet(14, 0);
    RwRenderStateSet(6, 0);
    RwRenderStateSet(8, 0);
    RwRenderStateSet(1, raster);
    RwRenderStateSet(12, 1);
    RwRenderStateSet(10, 5);
    RwRenderStateSet(11, 6);
    RwIm2DRenderIndexedPrimitive(3, motion_blur_quad, 4, motion_blur_quad_indices, 6);
    RwRenderStateSet(14, 0);
    RwRenderStateSet(6, 1);
    RwRenderStateSet(8, 1);
    RwRenderStateSet(1, 0);
    RwRenderStateSet(12, 0);
    RwRenderStateSet(10, 5);
    RwRenderStateSet(11, 6);
}

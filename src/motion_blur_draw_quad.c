/* motion_blur_draw_quad 0x1ba3e0: byte for byte the original's (match_check.py: MATCH, 2026-11-15, since each
 * vertex group is in its own do { } while (0) and the third vertex's second byte is pinned to a0 (a nudge), which
 * puts its pointer in a1).
 * Colours the four vertices with the packed colour's bytes (as 0..255 floats), then draws the quad twice with indexed
 * triangles: first with render state 9 on, 14/6/8 off, the raster bound (state 1), 12 on and blend modes 5/6 (states
 * 10/11); after it 14 off, 6 and 8 on, no raster, 12 off, the same blend modes (verified from the calls; the states'
 * names are open).
 * The original re-reads the packed colour's four bytes from its stack slot and recomputes every `cvt.s.w` for each
 * vertex, and its four groups are never merged or reordered: the bytes are read through a volatile view of the
 * parameter (a plain read is CSE'd into one set of registers and converted once) and an empty memory clobber keeps
 * each group's stores with its own loads, in vertex order, as the original's are (an empty asm writes no instruction).
 * Each group is inside its own `do { } while (0)`: its pointer's `addiu` then comes before the group's first `lbu`
 * and the first group's address build before its loads, as in the original (inferred; verified only by the match).
 */
#include "screenfx.h"
#include "renderware.h"

void motion_blur_draw_quad(int raster, MotionBlurColour colour)
{
    volatile unsigned char *c = (volatile unsigned char *)&colour;
    MotionBlurVertex *v0p, *v1p, *v2p, *v3p;
    asm volatile("" ::: "memory");
    do {
        v0p = &motion_blur_quad[0];
        v0p->colour[0] = c[0];
        v0p->colour[1] = c[1];
        v0p->colour[2] = c[2];
        v0p->colour[3] = c[3];
        asm volatile("" ::: "memory");
    } while (0);
    do {
        v1p = &motion_blur_quad[1];
        v1p->colour[0] = c[0];
        v1p->colour[1] = c[1];
        v1p->colour[2] = c[2];
        v1p->colour[3] = c[3];
        asm volatile("" ::: "memory");
    } while (0);
    do {
        register unsigned char b1 asm("$4");   /* nudge: the third vertex's second byte in a0 (which puts its pointer in a1, as the original has it); no call between its set and use */
        v2p = &motion_blur_quad[2];
        v2p->colour[0] = c[0];
        b1 = c[1];
        v2p->colour[1] = b1;
        v2p->colour[2] = c[2];
        v2p->colour[3] = c[3];
        asm volatile("" ::: "memory");
    } while (0);
    do {
        v3p = &motion_blur_quad[3];
        v3p->colour[0] = c[0];
        v3p->colour[1] = c[1];
        v3p->colour[2] = c[2];
        v3p->colour[3] = c[3];
        asm volatile("" ::: "memory");
    } while (0);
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

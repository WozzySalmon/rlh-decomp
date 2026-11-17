/* debug_draw_cube 0x1b0240: UNCHECKED (match_check.py: NO MATCH, 71 words differ, ours 179 words, original 179;
 * the layout (centre at sp+0, vertices at sp+16, the corner temporary at sp+304), the eight corner copies
 * (ldl/ldr/sdl/sdr, v0/v1), the render-state calls and the colour loop's registers and stores match, but each
 * corner's three loads and operations are still scheduled another way: the original loads x and y, subtracts x,
 * loads z, then subtracts y and z and only then stores the three, while the scheduler here finishes x and y before
 * the z load; the colour loop's decrement lands after its first store where the original has it after the fourth,
 * and its two pointer set-ups interleave with the colour loads the other way round).
 *
 * The debug view's wireframe cube: sets the render states (1 to 0, 7, 6 and 8 to 1), builds the 8 corners of a cube of side `size` about the centre
 * (centre +- size / 2), gives each vertex the colour's bytes 2, 1, 0, 3, transforms them (rw_im3d_transform) and, if that works, draws the 12 edges
 * as a line list with the index table at 0x350758 and ends the immediate-mode batch. Called when drawing actors (the port's note). Verified from
 * the words; the vertex layout beyond the position and colour is open.
 *
 * The source shapes the original's registers need: the colour loop's counter is pinned to a2 (a nudge; the
 * allocator otherwise uses v1 and moves the colour's second byte to a2), its pointer step is written at the end of
 * the body so the stores come first, and there is one empty asm before the loop and one after the loop pointer's
 * setup. Both are this file's scheduling device, not the original's: without the first the pre-regalloc scheduler
 * hoists the loop's three address set-ups to the top of the block (right after the render-state calls) and keeps
 * v0/v1, which the eight corner copies need; without the second they interleave with the colour loads. The third
 * kind, before each corner's z assignment, keeps that load below the corner's x and y subtracts, one step closer to
 * the original's per-corner schedule. */
#include "system.h"
#include "renderware.h"

void debug_draw_cube(RwV3d *centre, unsigned char *colour, float size)
{
    float half = size * 0.5f;
    RwV3d pos;
    Im3DVertex vertices[8];
    RwV3d corner;
    register int i asm("$6");   /* nudge: the original's colour-loop counter is in a2 */

    pos.x = centre->x;
    pos.y = centre->y;
    pos.z = centre->z;
    RwRenderStateSet(rwRENDERSTATETEXTURERASTER, 0);
    RwRenderStateSet(rwRENDERSTATESHADEMODE, rwSHADEMODEFLAT);
    RwRenderStateSet(rwRENDERSTATEZTESTENABLE, 1);
    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, 1);
    corner.x = pos.x - half;
    corner.y = pos.y - half;
    __asm__ __volatile__("");   /* nudge: keeps its z load below this corner's x and y subtracts */
    corner.z = pos.z - half;
    vertices[0].position = corner;
    corner.x = pos.x + half;
    corner.y = pos.y - half;
    __asm__ __volatile__("");   /* nudge: keeps its z load below this corner's x and y subtracts */
    corner.z = pos.z - half;
    vertices[1].position = corner;
    corner.x = pos.x + half;
    corner.y = pos.y - half;
    __asm__ __volatile__("");   /* nudge: keeps its z load below this corner's x and y subtracts */
    corner.z = pos.z + half;
    vertices[2].position = corner;
    corner.x = pos.x - half;
    corner.y = pos.y - half;
    __asm__ __volatile__("");   /* nudge: keeps its z load below this corner's x and y subtracts */
    corner.z = pos.z + half;
    vertices[3].position = corner;
    corner.x = pos.x - half;
    corner.y = pos.y + half;
    __asm__ __volatile__("");   /* nudge: keeps its z load below this corner's x and y subtracts */
    corner.z = pos.z - half;
    vertices[4].position = corner;
    corner.x = pos.x + half;
    corner.y = pos.y + half;
    __asm__ __volatile__("");   /* nudge: keeps its z load below this corner's x and y subtracts */
    corner.z = pos.z - half;
    vertices[5].position = corner;
    corner.x = pos.x + half;
    corner.y = pos.y + half;
    __asm__ __volatile__("");   /* nudge: keeps its z load below this corner's x and y subtracts */
    corner.z = pos.z + half;
    vertices[6].position = corner;
    corner.x = pos.x - half;
    corner.y = pos.y + half;
    __asm__ __volatile__("");   /* nudge: keeps its z load below this corner's x and y subtracts */
    corner.z = pos.z + half;
    vertices[7].position = corner;
    /* A scheduling fence: without it the pre-regalloc scheduler hoists the loop's three address
     * set-ups to the top of the block (right after the render-state calls) and keeps v0/v1, which
     * the original's eight corner copies use (asm fences of this kind are the file's own device,
     * not the original's). With it the set-ups stay at the loop, as the original's do. */
    __asm__ __volatile__("");
    {
        unsigned char *p = vertices[0].colour;

        __asm__ __volatile__("");
        for (i = 7; i >= 0; i--) {
            p[0] = colour[2];
            p[1] = colour[1];
            p[2] = colour[0];
            p[3] = colour[3];
            p += sizeof(Im3DVertex);
        }
    }
    if (rw_im3d_transform(vertices, 8, 0, 0)) {
        rw_im3d_render_lines(1, cube_edge_indices, 24);
        RwIm3DEnd();
    }
}

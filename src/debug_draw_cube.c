/* debug_draw_cube 0x1b0240: byte for byte the original's (match_check.py: MATCH, 2026-11-17, since the colour loop's pointer is set up after its four byte loads, behind an array address held in a0).
 *
 * The debug view's wireframe cube: sets the render states (1 to 0, 7, 6 and 8 to 1), builds the 8 corners of a cube of side `size` about the centre
 * (centre +- size / 2), gives each vertex the colour's bytes 2, 1, 0, 3, transforms them (rw_im3d_transform) and, if that works, draws the 12 edges
 * as a line list with the index table at 0x350758 and ends the immediate-mode batch. Called when drawing actors (the port's note). Verified from
 * the words; the vertex layout beyond the position and colour is open.
 *
 * The source shapes the original's schedule; the pins and empty asms below are this file's device, not the
 * original's. The corner arithmetic keeps its three results in f1/f2/f0 (pins: without them the scheduler finishes
 * one axis before loading the next) with an empty asm after each corner's x and y so its z load stays below them.
 * The colour loop's counter is pinned to a2 (the allocator otherwise uses v1 and moves the colour's second byte to
 * a2), and an empty asm at each end of the loop body keeps the four byte stores ahead of the pointer step and the
 * decrement after that step. The last two fences and the a0 pin decide the colour group's own order: with the
 * array's address pinned to a0 and defined behind a fence, its `addiu a0,sp,16` is scheduled ahead of the four byte
 * loads and the call needs no copy of it, while the colour pointer's `addiu v0,sp,28` is built after the first of
 * those loads. Handing the call a plain `vertices` instead computes that address at the call site, and it then lands
 * after the loads: 2 words off. The fence before the whole group keeps the pre-regalloc scheduler from hoisting the
 * loop's three address set-ups to the top of the block, where they would take v0/v1 that the eight corner copies
 * need.
 */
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
    {
    register float xx asm("$f1"); register float yy asm("$f2"); register float zz asm("$f0");
    xx=pos.x - half;
    yy=pos.y - half;
    zz=pos.z - half;
    corner.x=xx;
    __asm__ __volatile__("");
    corner.y=yy;
    corner.z=zz;
    vertices[0].position=corner;
    }

    {
    register float xx asm("$f1"); register float yy asm("$f2"); register float zz asm("$f0");
    xx=pos.x + half;
    yy=pos.y - half;
    zz=pos.z - half;
    corner.x=xx;
    __asm__ __volatile__("");
    corner.y=yy;
    corner.z=zz;
    vertices[1].position=corner;
    }

    {
    register float xx asm("$f1"); register float yy asm("$f2"); register float zz asm("$f0");
    xx=pos.x + half;
    yy=pos.y - half;
    zz=pos.z + half;
    corner.x=xx;
    __asm__ __volatile__("");
    corner.y=yy;
    corner.z=zz;
    vertices[2].position=corner;
    }

    {
    register float xx asm("$f1"); register float yy asm("$f2"); register float zz asm("$f0");
    xx=pos.x - half;
    yy=pos.y - half;
    zz=pos.z + half;
    corner.x=xx;
    __asm__ __volatile__("");
    corner.y=yy;
    corner.z=zz;
    vertices[3].position=corner;
    }

    {
    register float xx asm("$f1"); register float yy asm("$f2"); register float zz asm("$f0");
    xx=pos.x - half;
    yy=pos.y + half;
    zz=pos.z - half;
    corner.x=xx;
    __asm__ __volatile__("");
    corner.y=yy;
    corner.z=zz;
    vertices[4].position=corner;
    }

    {
    register float xx asm("$f1"); register float yy asm("$f2"); register float zz asm("$f0");
    xx=pos.x + half;
    yy=pos.y + half;
    zz=pos.z - half;
    corner.x=xx;
    __asm__ __volatile__("");
    corner.y=yy;
    corner.z=zz;
    vertices[5].position=corner;
    }

    {
    register float xx asm("$f1"); register float yy asm("$f2"); register float zz asm("$f0");
    xx=pos.x + half;
    yy=pos.y + half;
    zz=pos.z + half;
    corner.x=xx;
    __asm__ __volatile__("");
    corner.y=yy;
    corner.z=zz;
    vertices[6].position=corner;
    }

    {
    register float xx asm("$f1"); register float yy asm("$f2"); register float zz asm("$f0");
    xx=pos.x - half;
    yy=pos.y + half;
    zz=pos.z + half;
    corner.x=xx;
    __asm__ __volatile__("");
    corner.y=yy;
    corner.z=zz;
    vertices[7].position=corner;
    }
    {
        __asm__ __volatile__("");   /* nudge: keeps the loop's address set-ups out of the corner block */
        {
            /* nudge: the array's address in a0 from here on, so it is built ahead of the colour loads and
             * the requested vertices argument needs no copy (a0 is dead after the call, which reads it) */
            register Im3DVertex *va asm("$4") = vertices;
            __asm__ __volatile__("");   /* nudge: keeps the colour pointer's set-up below the first byte load */
            {
                unsigned char *p = vertices[0].colour;

                for (i = 7; i >= 0; i--) {
                    __asm__ __volatile__("");   /* nudge: keeps the four byte stores ahead of the pointer step */
                    p[0] = colour[2];
                    p[1] = colour[1];
                    p[2] = colour[0];
                    p[3] = colour[3];
                    p += sizeof(Im3DVertex);
                    __asm__ __volatile__("");   /* nudge: likewise, and keeps the decrement after the step */
                }
            }
            if (rw_im3d_transform(va, 8, 0, 0)) {
                rw_im3d_render_lines(1, cube_edge_indices, 24);
                RwIm3DEnd();
            }
        }
    }
}

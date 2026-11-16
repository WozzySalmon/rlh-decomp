/* debug_draw_cube 0x1b0240: UNCHECKED (match_check.py: NO MATCH, 84 words differ, ours 179 words, original 179;
 * the layout (centre at sp+0, vertices at sp+16, the corner temporary at sp+304), the eight corner copies
 * (ldl/ldr/sdl/sdr, v0/v1) and the colour loop's shape match; the three loads and operations of each corner are
 * scheduled in another order (the original hoists the x and y loads only, ours all three) and the loop's address
 * set-up is interleaved with the colour loads differently).
 *
 * The debug view's wireframe cube: sets the render states (1 to 0, 7, 6 and 8 to 1), builds the 8 corners of a cube of side `size` about the centre
 * (centre +- size / 2), gives each vertex the colour's bytes 2, 1, 0, 3, transforms them (rw_im3d_transform) and, if that works, draws the 12 edges
 * as a line list with the index table at 0x350758 and ends the immediate-mode batch. Called when drawing actors (the port's note). Verified from
 * the words; the vertex layout beyond the position and colour is open. */

#include "system.h"
#include "renderware.h"

void debug_draw_cube(RwV3d *centre, unsigned char *colour, float size)
{
    float half = size * 0.5f;
    RwV3d pos;
    Im3DVertex vertices[8];
    RwV3d corner;
    int i;

    pos.x = centre->x;
    pos.y = centre->y;
    pos.z = centre->z;
    RwRenderStateSet(rwRENDERSTATETEXTURERASTER, 0);
    RwRenderStateSet(rwRENDERSTATESHADEMODE, rwSHADEMODEFLAT);
    RwRenderStateSet(rwRENDERSTATEZTESTENABLE, 1);
    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, 1);
    corner.x = pos.x - half; corner.y = pos.y - half; corner.z = pos.z - half;
    vertices[0].position = corner;
    corner.x = pos.x + half; corner.y = pos.y - half; corner.z = pos.z - half;
    vertices[1].position = corner;
    corner.x = pos.x + half; corner.y = pos.y - half; corner.z = pos.z + half;
    vertices[2].position = corner;
    corner.x = pos.x - half; corner.y = pos.y - half; corner.z = pos.z + half;
    vertices[3].position = corner;
    corner.x = pos.x - half; corner.y = pos.y + half; corner.z = pos.z - half;
    vertices[4].position = corner;
    corner.x = pos.x + half; corner.y = pos.y + half; corner.z = pos.z - half;
    vertices[5].position = corner;
    corner.x = pos.x + half; corner.y = pos.y + half; corner.z = pos.z + half;
    vertices[6].position = corner;
    corner.x = pos.x - half; corner.y = pos.y + half; corner.z = pos.z + half;
    vertices[7].position = corner;
    /* A scheduling fence: without it the pre-regalloc scheduler hoists the loop's three address
     * set-ups to the top of the block (right after the render-state calls) and keeps v0/v1, which
     * the original's eight corner copies use (asm fences of this kind are the file's own device,
     * not the original's). With it the set-ups stay at the loop, as the original's do. */
    __asm__ __volatile__("");
    {
        unsigned char *p = vertices[0].colour;

        for (i = 7; i >= 0; i--, p += sizeof(Im3DVertex)) {
            p[0] = colour[2];
            p[1] = colour[1];
            p[2] = colour[0];
            p[3] = colour[3];
        }
    }
    if (rw_im3d_transform(vertices, 8, 0, 0)) {
        rw_im3d_render_lines(1, cube_edge_indices, 24);
        RwIm3DEnd();
    }
}

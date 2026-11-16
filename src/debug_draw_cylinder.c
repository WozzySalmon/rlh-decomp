/* debug_draw_cylinder 0x1aac80: UNCHECKED (match_check.py: NO MATCH, 131 words differ, ours 136 words, original
 * 146; the index loop, the vertex pointer and the four temporary addresses now have the original's shape, but
 * GCC's register allocation does not: the original spills the first vertex's x and z to a 16-byte slot at sp+1680
 * and reloads them after the first call, and saves only f20 and f21, while ours keeps those values in callee-saved
 * float registers (f22, f23) and builds a 1952-byte frame against the original's 1968, so nearly every word names
 * another float or stack register; 6 runs).
 * The original's stack layout (verified from the offsets; which temporary each slot is, inferred): indices sp+0, vertices sp+240, the spilled pair sp+1680, colour sp+1696, top sp+1712, uv1 sp+1728, position sp+1744, uv0 sp+1760, four addresses of temporaries sp+1776-1788.
 * The debug view's wireframe cylinder (the port's note; collision_cylinder_bounds calls it with the body's position, step and radius): 20 segments round the
 * point `at`; each makes a bottom and a top vertex (at.x + radius * sin, at.y, at.z + radius * cos, and the top at at.y + height), white with alpha 0 and uv 0 (debug_line_vertex_set),
 * and three edges (2i, 2i + 1), (2i, (2i + 2) % 40), (2i + 1, (2i + 3) % 40); then transforms the 40 vertices (rw_im3d_transform), and if that works draws the 120
 * indices as lines and ends the batch. Verified from the words; the parameter roles and the table names are inferred. */
#include "maths.h"
#include "renderware.h"
#include "system.h"

void debug_draw_cylinder(RwV3d *at, float height, float radius)
{
    short indices[120];
    Im3DVertex vertices[40];
    Im3DVertex *vertex;
    short *index;
    int i;
    int n;

    index = indices;
    n = 0;
    for (i = 0; i < 20; i++) {
        int angle = (i * 2048 / 20) & TURN_MASK;
        RwV3d position;
        RwV3d top;
        float uv0[2];
        float uv1[2];
        unsigned char colour[4];

        uv0[0] = 0;
        uv0[1] = 0;
        position.x = at->x + radius * sin_table[angle];
        position.y = at->y;
        position.z = at->z + radius * cos_table[angle];
        colour[0] = 255;
        colour[1] = 255;
        colour[2] = 255;
        colour[3] = 0;
        vertex = &vertices[n];
        debug_line_vertex_set(vertex, colour, &position, uv0);
        top.x = position.x;
        top.y = at->y + height;
        top.z = position.z;
        colour[0] = 255;
        colour[1] = 255;
        colour[2] = 255;
        colour[3] = 0;
        uv1[0] = 0;
        uv1[1] = 0;
        debug_line_vertex_set(vertex + 1, colour, &top, uv1);
        index[0] = n;
        index[1] = n + 1;
        index[2] = n;
        index[3] = (n + 2) % 40;
        index[4] = n + 1;
        index[5] = (n + 3) % 40;
        index += 6;
        n += 2;
    }
    if (rw_im3d_transform(vertices, 40, 0, 0)) {
        rw_im3d_render_lines(1, indices, 120);
        RwIm3DEnd();
    }
}

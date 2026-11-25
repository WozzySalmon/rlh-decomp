/* debug_draw_cylinder 0x1aac80: UNCHECKED (match_check.py: NO MATCH, 40 words differ, ours 146 words, original
 * 146; first vertex's -1 load hoists into the divide stall in t0 (pushing cos_table to t1) instead of v0 after the
 * table loads, and s1/s4 swap in the prologue; the second half (+0x144..+0x248) matches).
 * The original's stack layout (verified from the offsets; which temporary each slot is, inferred): indices sp+0,
 * vertices sp+240, the vertex's xz pair sp+1680, colour sp+1696, top sp+1712, uv1 sp+1728, position sp+1744,
 * uv0 sp+1760, four addresses of temporaries sp+1776-1788.
 * The debug view's wireframe cylinder (the port's note; collision_cylinder_bounds calls it with the body's
 * position, step and radius): 20 segments round the point `at`; each makes a bottom and a top vertex
 * (at.x + radius * cos, at.y, at.z + radius * sin, and the top at at.y + height), white with alpha 0 and uv 0
 * (debug_line_vertex_set), and three edges (2i, 2i + 1), (2i, (2i + 2) % 40), (2i + 1, (2i + 3) % 40); then
 * transforms the 40 vertices (rw_im3d_transform), and if that works draws the 120 indices as lines and ends the
 * batch. Verified from the words; the parameter roles and the table names are inferred. */
#include "maths.h"
#include "renderware.h"
#include "system.h"

typedef struct {
    float spot[4];
    union {
        float scaled[4];
        signed char colour[4];
    } c;
    union {
        float dir[4];
        float top[4];
    } d;
    union {
        float atxy[4];
        float uv1[4];
    } u;
    float position[4];
    float uv0[4];
} CylTemps;

void debug_draw_cylinder(RwV3d *at, float height, float radius)
{
    short indices[120];
    Im3DVertex vertices[40];
    Im3DVertex *vertex;
    short *index;
    CylTemps t;
    int i;
    int n;
    int lit = 0xffffff;
    int col;

    index = indices;
    n = 0;
    for (i = 0; i < 20; i++) {
        int angle = ((i * 2048) / 20) & TURN_MASK;
        float cv = cos_table[angle];
        float sv = sin_table[angle];

        t.u.atxy[0] = at->x;
        t.u.atxy[1] = at->z;
        t.position[1] = at->y;
        t.uv0[0] = 0;
        t.uv0[1] = 0;
        t.d.dir[0] = cv;
        t.d.dir[1] = sv;
        t.c.scaled[0] = radius * t.d.dir[0];
        t.c.scaled[1] = radius * t.d.dir[1];
        t.spot[0] = t.c.scaled[0] + t.u.atxy[0];
        t.spot[1] = t.c.scaled[1] + t.u.atxy[1];
        vertex = &vertices[n];
        /* nudge: assigning both -1 and 0 to `col` inside the loop keeps -1 from hoisting out of the loop
         * and spilling `vertices` onto the stack. */
        col = -1;
        t.c.colour[0] = col;
        t.c.colour[1] = col;
        t.c.colour[2] = lit;
        col = 0;
        t.c.colour[3] = col;
        t.position[0] = t.spot[0];
        t.position[2] = t.spot[1];
        debug_line_vertex_set(vertex, (unsigned char *)t.c.colour, (RwV3d *)&t.position[0], t.uv0);
        t.d.top[0] = t.spot[0];
        t.d.top[1] = at->y + height;
        t.d.top[2] = t.spot[1];
        col = -1;
        t.c.colour[1] = col;
        t.c.colour[0] = col;
        t.c.colour[2] = lit;
        col = 0;
        t.c.colour[3] = col;
        t.u.uv1[0] = 0;
        t.u.uv1[1] = 0;
        debug_line_vertex_set(vertex + 1, (unsigned char *)t.c.colour, (RwV3d *)&t.d.top[0], t.u.uv1);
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

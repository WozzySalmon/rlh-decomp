/* debug_draw_cylinder 0x1aac80: UNCHECKED (match_check.py: NO MATCH, 157 words differ, ours 158 words, original 146; first translation: the original's frame is 1968 bytes against ours 1984, it keeps pointers to its temporaries in the frame and shares stack slots between scoped temporaries, which ours does not reproduce). 3 runs.
 * The debug view's wireframe cylinder (the port's note; collision_cylinder_bounds calls it with the body's position, step and radius): 20 segments round the
 * point `at`; each makes a bottom and a top vertex (at + radius * (cos, sin) in x and z, and at.y / at.y + height), white with alpha 0 and uv 0 (debug_line_vertex_set),
 * and three edges (2i, 2i + 1), (2i, (2i + 2) % 40), (2i + 1, (2i + 3) % 40); then transforms the 40 vertices (rw_im3d_transform), and if that works draws the 120
 * indices as lines and ends the batch. Verified from the words; the parameter roles and the table names are inferred. */
#include "maths.h"
#include "renderware.h"
#include "system.h"

void debug_draw_cylinder(RwV3d *at, float height, float radius)
{
    short indices[120];
    Im3DVertex vertices[40];
    RwV3d position;
    RwV3d offset;
    RwV3d top;
    unsigned char colour[4];
    float uv0[2];
    float uv1[2];
    int i;
    int n;

    n = 0;
    for (i = 0; i < 20; i++) {
        int angle = (i * 2048 / 20) & TURN_MASK;

        uv0[0] = 0;
        uv0[1] = 0;
        offset.x = radius * cos_table[angle];
        offset.z = radius * sin_table[angle];
        position.x = at->x + offset.x;
        position.y = at->y;
        position.z = at->z + offset.z;
        colour[0] = 255;
        colour[1] = 255;
        colour[2] = 255;
        colour[3] = 0;
        debug_line_vertex_set(&vertices[n], colour, &position, uv0);
        top.x = position.x;
        top.y = at->y + height;
        top.z = position.z;
        colour[0] = 255;
        colour[1] = 255;
        colour[2] = 255;
        colour[3] = 0;
        uv1[0] = 0;
        uv1[1] = 0;
        debug_line_vertex_set(&vertices[n + 1], colour, &top, uv1);
        indices[6 * i] = n;
        indices[6 * i + 1] = n + 1;
        indices[6 * i + 2] = n;
        indices[6 * i + 3] = (n + 2) % 40;
        indices[6 * i + 4] = n + 1;
        indices[6 * i + 5] = (n + 3) % 40;
        n += 2;
    }
    if (rw_im3d_transform(vertices, 40, 0, 0)) {
        rw_im3d_render_lines(1, indices, 120);
        RwIm3DEnd();
    }
}

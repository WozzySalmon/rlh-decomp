/* debug_draw_box 0x1aaec8: UNCHECKED (match_check.py: NO MATCH, 251 words differ, ours 251 words, original 216; first translation: the original hoists only the matrix row x components and the size, reading the y and z components through row pointers in the loop, and uses a 624-byte frame, ours hoists every load into float registers and uses 736; closest attempt). 6 runs.
 * The debug view's oriented wireframe box (the port's note; collision_prop_bounds calls it with a matrix copy and the body's size): builds the 8 corners of a
 * box of size `size` about the matrix's centre row (x and y from the signs table, z from -0.5, scaled by the size, turned by the matrix's three axis rows and
 * moved by its position row; each corner pair is the near corner and the same plus size.z along the at axis), gives each vertex colour 255 and uv 0, builds
 * the 12 edges as (2i, 2i + 1), (2i, (2i + 2) % 8), (2i + 1, (2i + 3) % 8), transforms the vertices (rw_im3d_transform) and, if that works, draws the lines
 * (24 indices) and ends the batch. Verified from the words; the last three parameters are not read here (inferred from the caller). */
#include "maths.h"
#include "renderware.h"
#include "system.h"

void debug_draw_box(struct RwMatrix *axes, RwV3d *size, RwV3d *up, RwV3d *at, RwV3d *centre)
{
    RwV3d rz, ry, rx, s1, s2, unit, local, p;
    float ys[4] = {0.5f, -0.5f, -0.5f, 0.5f};
    float xs[4] = {0.5f, 0.5f, -0.5f, -0.5f};
    Im3DVertex vertices[8];
    short indices[12];
    int i;
    int n;

    n = 0;
    for (i = 0; i < 4; i++) {
        unit.x = xs[i];
        unit.y = ys[i];
        unit.z = -0.5f;
        local.x = unit.x * size->x;
        local.y = unit.y * size->y;
        local.z = unit.z * size->z;
        rx.x = local.x * axes->right.x;
        rx.y = local.x * axes->right.y;
        rx.z = local.x * axes->right.z;
        ry.x = local.y * axes->up.x;
        ry.y = local.y * axes->up.y;
        ry.z = local.y * axes->up.z;
        rz.x = local.z * axes->at.x;
        rz.y = local.z * axes->at.y;
        rz.z = local.z * axes->at.z;
        s1.x = rx.x + ry.x;
        s1.y = rx.y + ry.y;
        s1.z = rx.z + ry.z;
        s2.x = s1.x + rz.x;
        s2.y = s1.y + rz.y;
        s2.z = s1.z + rz.z;
        p.x = s2.x + axes->pos.x;
        p.y = s2.y + axes->pos.y;
        p.z = s2.z + axes->pos.z;
        vertices[2 * i].position = p;
        vertices[2 * i].colour[0] = 255;
        vertices[2 * i].colour[1] = 255;
        vertices[2 * i].colour[2] = 255;
        vertices[2 * i].colour[3] = 255;
        *(float *)((char *)&vertices[2 * i] + 0x1c) = 0;
        *(float *)((char *)&vertices[2 * i] + 0x20) = 0;
        local.x = p.x + size->z * axes->at.x;
        local.y = p.y + size->z * axes->at.y;
        local.z = p.z + size->z * axes->at.z;
        vertices[2 * i + 1].position = local;
        vertices[2 * i + 1].colour[0] = 255;
        vertices[2 * i + 1].colour[1] = 255;
        vertices[2 * i + 1].colour[2] = 255;
        vertices[2 * i + 1].colour[3] = 255;
        *(float *)((char *)&vertices[2 * i + 1] + 0x1c) = 0;
        *(float *)((char *)&vertices[2 * i + 1] + 0x20) = 0;
        indices[3 * i * 2] = n;
        indices[3 * i * 2 + 1] = n + 1;
        indices[3 * i * 2 + 2] = n;
        indices[3 * i * 2 + 3] = (n + 2) % 8;
        indices[3 * i * 2 + 4] = n + 1;
        indices[3 * i * 2 + 5] = (n + 3) % 8;
        n += 2;
    }
    if (rw_im3d_transform(vertices, 8, 0, 0)) {
        rw_im3d_render_lines(1, indices, 24);
        RwIm3DEnd();
    }
}

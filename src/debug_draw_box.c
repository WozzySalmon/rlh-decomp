/* debug_draw_box 0x1aaec8: UNCHECKED (match_check.py: NO MATCH, 215 words differ, ours 197 words, original 216;
 * the vertices and indices are written through advancing pointers as the original does (Im3DVertex is 0x24 bytes,
 * so each pass writes the vertex pair ending at its t1 pointer, at t1 - 0x24 and t1) and the frame is the
 * original's 624 bytes, but ours hoists right.y/z, up.y/z, at.y/z and pos.y/z into callee-saved f20 to f27 (saved
 * and restored) where the original reads the y and z components through its row pointers inside the loop and saves
 * no float register, so its registers and scheduling differ throughout).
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
    short indices[24];
    Im3DVertex vertices[8];
    float xs[4] = {0.5f, 0.5f, -0.5f, -0.5f};
    float ys[4] = {0.5f, -0.5f, -0.5f, 0.5f};
    RwV3d p, local, unit, s2, s1, rx, ry, rz;
    Im3DVertex *vertex;
    short *index;
    int i, n;

    vertex = vertices;
    index = indices;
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
        vertex->position = p;
        vertex->colour[0] = 255;
        vertex->colour[1] = 255;
        vertex->colour[2] = 255;
        vertex->colour[3] = 255;
        *(float *)((char *)vertex + 0x1c) = 0;
        *(float *)((char *)vertex + 0x20) = 0;
        vertex++;
        p.x = p.x + size->z * axes->at.x;
        p.y = p.y + size->z * axes->at.y;
        p.z = p.z + size->z * axes->at.z;
        vertex->position = p;
        vertex->colour[0] = 255;
        vertex->colour[1] = 255;
        vertex->colour[2] = 255;
        vertex->colour[3] = 255;
        *(float *)((char *)vertex + 0x1c) = 0;
        *(float *)((char *)vertex + 0x20) = 0;
        vertex++;
        index[0] = n;
        index[1] = n + 1;
        index[2] = n;
        index[3] = (n + 2) % 8;
        index[4] = n + 1;
        index[5] = (n + 3) % 8;
        index += 6;
        n += 2;
    }
    if (rw_im3d_transform(vertices, 8, 0, 0)) {
        rw_im3d_render_lines(1, indices, 24);
        RwIm3DEnd();
    }
}

/* debug_draw_box 0x1aaec8: UNCHECKED (match_check.py: NO MATCH, 189 words differ, ours 216 words, original 216;
 * the whole box loop's registers and instruction order: nine callee-saved integer registers where the original
 * saves eight, and a multiply in the loop where the original adds a strength-reduced byte offset to two array
 * bases).
 * The vertices and indices are written through advancing pointers (Im3DVertex is 0x24 bytes, so each pass writes the
 * vertex pair ending at its t1 pointer, at t1 - 0x24 and t1), the frame holds the original's locals in its slots
 * (p, local, unit, s2, s1, rx, ry, rz, the sign tables and the vertex and index arrays), and the eleven
 * loop-invariant floats are pinned to the original's $f9-$f19 so that no float register is saved.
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
    RwV3d p, local, unit, s1, s2, rx, ry, rz;
    register Im3DVertex *vertex asm("$9");
    register short *index asm("$8");
    int i;
    register int n asm("$11");
    register RwV3d *u asm("$25");
    register RwV3d *a asm("$14");
    register RwV3d *o asm("$16");
    register float *xp asm("$21");
    register float *yp asm("$20");
    register int c255 asm("$10");
    register float h_sz asm("$f9");
    register float h_atx asm("$f10");
    register float h_prod asm("$f16");
    register float h_sx asm("$f18");
    register float h_sy asm("$f17");
    register float h_rx asm("$f15");
    register float h_ry asm("$f14");
    register float h_rz asm("$f13");
    register float h_ux asm("$f12");
    register float h_px asm("$f11");
    register float h_neg asm("$f19");

    h_sz = size->z;
    h_atx = axes->at.x;
    h_prod = h_sz * h_atx;
    h_sx = size->x;
    h_sy = size->y;
    h_rx = axes->right.x;
    h_ry = axes->right.y;
    h_rz = axes->right.z;
    h_ux = axes->up.x;
    h_px = axes->pos.x;
    h_neg = -0.5f;
    u = &axes->up;
    a = &axes->at;
    o = &axes->pos;
    xp = xs;
    yp = ys;
    c255 = 255;
    vertex = vertices + 1;
    index = indices;
    n = 0;
    for (i = 0; i < 4; i++) {
        unit.y = yp[i];
        unit.x = xp[i];
        unit.z = h_neg;
        asm volatile("" ::: "memory");   /* nudge: keep the three reads as reloads of unit's slots */
        local.x = unit.x * h_sx;
        local.y = unit.y * h_sy;
        local.z = unit.z * h_sz;

        rx.x = local.x * h_rx;
        ry.x = local.y * h_ux;
        rz.x = local.z * h_atx;
        s1.x = rx.x + ry.x;
        s2.x = s1.x + rz.x;
        p.x = s2.x + h_px;
        asm volatile("");

        rx.y = local.x * h_ry;
        ry.y = local.y * *(volatile float *)&u->y;
        rz.y = local.z * *(volatile float *)&a->y;
        s1.y = rx.y + ry.y;
        s2.y = s1.y + rz.y;
        p.y = s2.y + *(volatile float *)&o->y;
        asm volatile("");

        rx.z = local.x * h_rz;
        ry.z = local.y * *(volatile float *)&u->z;
        rz.z = local.z * *(volatile float *)&a->z;
        s1.z = rx.z + ry.z;
        s2.z = s1.z + rz.z;
        p.z = s2.z + *(volatile float *)&o->z;
        asm volatile("");

        unit.x = p.x;
        unit.y = p.y;
        unit.z = p.z;
        (vertex - 1)->position = unit;
        {
            unsigned char *c0 = vertices[i * 2].colour;

            c0[0] = c255;
            c0[3] = c255;
            c0[1] = c255;
            c0[2] = c255;
        }
        (vertex - 1)->u = 0;
        (vertex - 1)->v = 0;
        local.x = p.x + h_prod;
        local.y = p.y + h_sz * *(volatile float *)&a->y;
        local.z = p.z + h_sz * *(volatile float *)&a->z;
        unit.x = local.x;
        unit.y = local.y;
        unit.z = local.z;
        vertices[i * 2 + 1].position = unit;
        vertex->colour[0] = c255;
        vertex->colour[1] = c255;
        vertex->colour[2] = c255;
        vertex->colour[3] = c255;
        index[0] = n;
        index[3] = (n + 2) % 8;
        index[1] = n + 1;
        index[5] = (n + 3) % 8;
        index[4] = n + 1;
        index[2] = n;
        vertex->u = 0;
        vertex->v = 0;
        index += 6;
        n += 2;
        vertex += 2;
    }
    if (rw_im3d_transform(vertices, 8, 0, 0)) {
        rw_im3d_render_lines(1, indices, 24);
        RwIm3DEnd();
    }
}

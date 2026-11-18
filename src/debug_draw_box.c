/* debug_draw_box 0x1aaec8: UNCHECKED (match_check.py: NO MATCH, 165 words differ, ours 216 words, original 216;
 * loop register allocation and float schedule still differ; nine saved registers against eight and one shared
 * sign-table high half).
 * The vertices and indices are written through an advancing pointer (Im3DVertex is 0x24 bytes, so each pass writes
 * the vertex pair ending at its t1 pointer, at t1 - 0x24 and t1) and the two corners the sign tables address are
 * reached as `base + off` with a byte offset that steps 72 a pass, as the original adds a strength-reduced offset
 * to a hoisted base (its multiply by 72 is gone, so no `mult` is in the loop); `base` is re-set to the array's
 * address at the end of each pass, which is where the original's `daddu` copies its base back.
 * The frame holds the original's locals in its slots (p, local, unit, s2, s1, rx, ry, rz, the sign tables and the
 * vertex and index arrays; s2 is declared before s1 as the original has them). The eleven loop-invariant floats
 * are pinned to the original's $f9-$f19, and the first block's `lx`/`ly` are pinned to $f0/$f3; these are nudges.
 * The three `asm volatile("" ::: "memory")` fences keep the table loads, the first position copy and the loop's
 * step in the original's block order; they write no instruction and move no store across a call.
 * The debug view's oriented wireframe box (the port's note; collision_prop_bounds calls it with a matrix copy
 * and the body's size): builds the 8 corners of a box of size `size` about the matrix's centre row (x and y from
 * the signs table, z from -0.5, scaled by the size, turned by the matrix's three axis rows and moved by its
 * position row; each corner pair is the near corner and the same plus size.z along the at axis), gives each
 * vertex colour 255 and uv 0, builds the 12 edges as (2i, 2i + 1), (2i, (2i + 2) % 8), (2i + 1, (2i + 3) % 8),
 * transforms the vertices (rw_im3d_transform) and, if that works, draws the lines (24 indices) and ends the
 * batch. Verified from the words; the last three parameters are not read here (inferred from the caller). */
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
    register short *index asm("$8");    /* nudge: the original's index pointer in t0 */
    register int i asm("$24");          /* nudge: the loop counter the original keeps in $24 */
    register int off asm("$15");        /* nudge: the step-72 byte offset the original keeps in $15 */
    Im3DVertex *base;
    register RwV3d *un asm("$17");      /* nudge: unit's address, which the original keeps in a saved register */
    register int n asm("$11");         /* nudge: the edge counter the original keeps in t3 */
    register RwV3d *u asm("$25");      /* nudge: the original's axes->up address in t9 */
    register RwV3d *a asm("$14");      /* nudge: the original's axes->at address in t6 */
    register RwV3d *o asm("$16");      /* nudge: the original's axes->pos address in s0 */
    register float *xp asm("$21");    /* nudge: the original's xs base in s5 */
    register float *yp asm("$5");     /* nudge: the original's ys base in a1 */
    int c255;
    /* nudge: these eleven loop-invariant floats land in the original's $f9-$f19 */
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
    off = 0;
    base = vertices;
    un = &unit;
    for (i = 0; i < 4; i++) {
        register float lx asm("$f0");  /* nudge: the first block's local.x in f0 */
        register float ly asm("$f3");  /* nudge: the first block's local.y in f3 */
        float lz;

        unit.y = yp[i];
        asm volatile("" ::: "memory");   /* nudge: keep the y store before the x store */
        unit.x = xp[i];
        un->z = h_neg;

        lx = unit.x * h_sx; local.x = lx;
        lz = unit.z * h_sz; local.z = lz;
        rx.z = lx * h_rz;
        rx.y = lx * h_ry;

        ly = unit.y * h_sy; local.y = ly;
        ry.y = ly * u->y;
        rx.x = lx * h_rx;
        ry.x = ly * h_ux;
        rz.x = lz * h_atx;
        s1.y = rx.y + ry.y;
        rz.y = lz * a->y;
        rz.z = lz * a->z;
        ry.z = ly * u->z;
        s1.x = rx.x + ry.x;
        s2.x = s1.x + rz.x;
        s2.y = s1.y + rz.y;
        s1.z = rx.z + ry.z;
        p.y = s2.y + o->y;
        p.x = s2.x + h_px;
        s2.z = s1.z + rz.z;
        p.z = s2.z + o->z;

        unit.x = p.x;
        unit.y = p.y;
        unit.z = p.z;
        (vertex - 1)->position = unit;
        asm volatile("" ::: "memory");   /* nudge: keep the first position copy ahead of the colour and index work */
        {
            /* this pass's first vertex as a byte address; 12..15 are its colour bytes (Im3DVertex +0x0c), written
             * as byte offsets because the named field costs 18 words here */
            unsigned char *c0 = (unsigned char *)base + off;

            c0[12] = c255;
            c0[15] = c255;
            c0[13] = c255;
            c0[14] = c255;
        }
        (vertex - 1)->u = 0;
        (vertex - 1)->v = 0;
        local.x = p.x + h_prod;
        unit.x = local.x;
        local.y = p.y + h_sz * a->y;
        local.z = p.z + h_sz * a->z;
        unit.y = local.y;
        unit.z = local.z;
        *(RwV3d *)((char *)(base + 1) + off) = unit;
        vertex->colour[0] = c255;
        vertex->colour[1] = c255;
        vertex->colour[2] = c255;
        vertex->colour[3] = c255;
        index[4] = n + 1;
        index[3] = (n + 2) % 8;
        index[5] = (n + 3) % 8;
        index[2] = n;
        index[0] = n;
        index[1] = n + 1;
        vertex->u = 0;
        vertex->v = 0;
        asm volatile("" ::: "memory");   /* nudge: hold the loop step after the index stores */
        index += 6;
        n += 2;
        vertex += 2;
        off += 72;
        /* the original re-establishes both of its pointer bases at the end of each pass (daddu t4,s2 /
         * daddu t5,s6), values that did not change; these two re-set the same values here */
        base = vertices;
        un = &unit;
    }
    if (rw_im3d_transform(base, 8, 0, 0)) {
        rw_im3d_render_lines(1, indices, 24);
        RwIm3DEnd();
    }
}

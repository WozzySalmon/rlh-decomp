/* debug_draw_box 0x1aaec8: byte for byte the original's (match_check.py: MATCH).
 * The debug view's oriented wireframe box (the port's note; collision_prop_bounds calls it with a matrix copy
 * and the body's size): builds the 8 corners of a box of size `size` about the matrix's centre row (x and y from
 * the signs table, z from -0.5, scaled by the size, turned by the matrix's three axis rows and moved by its
 * position row; each corner pair is the near corner and the same plus size.z along the at axis), gives each
 * vertex colour 255 and uv 0, builds the 12 edges as (2i, 2i + 1), (2i, (2i + 2) % 8), (2i + 1, (2i + 3) % 8),
 * transforms the vertices (rw_im3d_transform) and, if that works, draws the lines (24 indices) and ends the
 * batch. Verified from the words. */
#include "maths.h"
#include "renderware.h"
#include "system.h"

/* nudge: inline vector helpers with out-pointers keep the matrix rows' y/z reloads,
 * stack temporary slots, and float schedule matching the original. */
static __inline__ void vec3_scale(RwV3d *dst, float s, RwV3d *src)
{
    float x = s * src->x;
    float y = s * src->y;
    float z = s * src->z;

    dst->x = x;
    dst->y = y;
    dst->z = z;
}

static __inline__ void vec3_add(RwV3d *dst, RwV3d *a, RwV3d *b)
{
    float x = a->x + b->x;
    float y = a->y + b->y;
    float z = a->z + b->z;

    dst->x = x;
    dst->y = y;
    dst->z = z;
}

static __inline__ void vec3_add_scaled(RwV3d *dst, RwV3d *a, RwV3d *b, float s)
{
    float x = a->x + s * b->x;
    float y = a->y + s * b->y;
    float z = a->z + s * b->z;

    dst->x = x;
    dst->y = y;
    dst->z = z;
}

static __inline__ void vec3_mul(RwV3d *dst, RwV3d *a, RwV3d *b)
{
    float x = a->x * b->x;
    float y = a->y * b->y;
    float z = a->z * b->z;

    dst->x = x;
    dst->y = y;
    dst->z = z;
}

static __inline__ void vec3_set(RwV3d *dst, float x, float y, float z)
{
    dst->y = y;
    dst->x = x;
    dst->z = z;
}

/* nudge: RenderWare's RwIm3DVertexSetPos, RwIm3DVertexSetRGBA, RwIm3DVertexSetU and
 * RwIm3DVertexSetV macro shapes (do/while(0) on Pos/RGBA and pointer access on U/V)
 * keep the vertex store order and GIV layout. */
#define SET_POS(vert, pt) do { \
    unit.x = (pt).x; \
    unit.y = (pt).y; \
    unit.z = (pt).z; \
    (vert)->position = unit; \
} while (0)

#define SET_RGBA(vert, r, g, b, a) do { \
    unsigned char *_c = (vert)->colour; \
    _c[0] = (r); \
    _c[1] = (g); \
    _c[2] = (b); \
    _c[3] = (a); \
} while (0)

#define SET_U(vert, _u) ((vert)->u = (_u))
#define SET_V(vert, _v) ((vert)->v = (_v))

void debug_draw_box(struct RwMatrix *axes, RwV3d *size)
{
    short indices[24];
    Im3DVertex vertices[8];
    float xs[4] = {0.5f, 0.5f, -0.5f, -0.5f};
    float ys[4] = {0.5f, -0.5f, -0.5f, 0.5f};
    RwV3d p, local, unit, s2, s1, rx, ry, rz;
    int i, n, idx;

    n = 0;
    idx = 0;
    for (i = 0; i < 4; i++) {
        vec3_set(&unit, xs[i], ys[i], -0.5f);
        vec3_mul(&local, &unit, size);

        vec3_scale(&rx, local.x, &axes->right);
        vec3_scale(&ry, local.y, &axes->up);
        vec3_add(&s1, &rx, &ry);
        vec3_scale(&rz, local.z, &axes->at);
        vec3_add(&s2, &s1, &rz);
        vec3_add(&p, &s2, &axes->pos);

        vec3_add_scaled(&local, &p, &axes->at, size->z);

        SET_POS(&vertices[n], p);
        SET_RGBA(&vertices[n], 255, 255, 255, 255);
        SET_U(&vertices[n], 0.0f);
        SET_V(&vertices[n], 0.0f);

        SET_POS(&vertices[n + 1], local);
        SET_RGBA(&vertices[n + 1], 255, 255, 255, 255);
        SET_U(&vertices[n + 1], 0.0f);
        SET_V(&vertices[n + 1], 0.0f);

        indices[idx + 0] = n;
        indices[idx + 1] = n + 1;
        indices[idx + 2] = n;
        indices[idx + 3] = (n + 2) % 8;
        indices[idx + 4] = n + 1;
        indices[idx + 5] = (n + 3) % 8;
        n += 2;
        idx += 6;
    }
    if (rw_im3d_transform(vertices, 8, 0, 0)) {
        rw_im3d_render_lines(1, indices, 24);
        RwIm3DEnd();
    }
}

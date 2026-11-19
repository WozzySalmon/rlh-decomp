/* flash_quad_draw 0x1bdb00: draws one billboarded quad of the effects' atlas as six immediate-mode vertices
 * (two triangles) for flashes_draw. The quad is a diamond around position: its corners are position plus and
 * minus two half axes taken from the first two columns of the camera matrix, each scaled by size times the
 * sine and cosine of the spin angle (both zero/one when the angle is 0 or below), so the quad turns with the
 * angle (verified: the sin_table / cos_table lookups by angle & 0x7ff and the matrix loads).
 * The tint floats are the colour, 0 to 255 each, taken as bytes (verified: the truncations and byte stores);
 * the four atlas corners are u0,v0 / u1,v0 / u1,v1 / u0,v1 (verified: the recorded floats' offsets).
 * The vertices go to the caller's 0x24-byte immediate-mode records, position at +0x00, colour bytes at +0x0c,
 * u at +0x1c and v at +0x20 (verified: the stores); 6 records, one after the other.
 *
 * NO MATCH (match_check.py, 2026-11-19: 168 words differ, ours 267 words, original 267; was 266). What gave the
 * original's shape (verified by match_check):
 * - the colour copied through a pointer to the local copy (tint), so each vertex reads the four floats again;
 * - the vertex writes as a macro over the caller's pointer, stepped by vertices++ (the original's addiu 36);
 *   the colour bytes through a pointer to out->colour;
 * - the second half axis computed before the first; the corners written 3, 1, 0, 2.
 * Still different (open): the order of the sine and cosine loads (ours loads the cosine first), the registers of
 * the half axes, the order of the corner sums, and in each vertex the copy's three stores, which ours puts before
 * the u and v stores. A search over the six half-axis statements' orders finds nothing better. */
#include "burst.h"
#include "renderware.h"

/* One vertex: the colour bytes (0 to 255 each, from the tint), u and v, then the position through a temporary
 * as a 12-byte copy (verified: the ldl/ldr pair). */
#define FLASH_QUAD_VERTEX(out, tint, ua, va, corner) do { \
    RwV3d copy; \
    unsigned char *c = (out)->colour; \
    c[0] = (unsigned char)(tint)->v[0]; \
    c[1] = (unsigned char)(tint)->v[1]; \
    c[2] = (unsigned char)(tint)->v[2]; \
    c[3] = (unsigned char)(tint)->v[3]; \
    (out)->u = ua; \
    (out)->v = va; \
    copy.x = (corner)->v[0]; \
    copy.y = (corner)->v[1]; \
    copy.z = (corner)->v[2]; \
    (out)->position = copy; \
} while (0)

void flash_quad_draw(Im3DVertex *vertices, int spin, RwV3d *position, Vec4f *colour,
                     float size, float u0, float v0, float u1, float v1, RwMatrix *matrix)
{
    Vec4f tint;                /* the colour, copied so a vertex write cannot change the ones after it */
    Vec4f *tp = &tint;
    Vec4f corner[4];           /* the four corners; the original keeps them 16 bytes apart, a fourth float unused */
    float sa;
    float cb;
    float dx1, dy1, dz1, dx2, dy2, dz2;

    *tp = *colour;
    if (spin > 0) {
        sa = size * sin_table[spin & TURN_MASK];
        cb = size * cos_table[spin & TURN_MASK];
    } else {
        sa = 0.0f;
        cb = size;
    }

    dx2 = matrix->right.x * cb - sa * matrix->right.y;
    dy2 = matrix->up.x * cb - sa * matrix->up.y;
    dz2 = matrix->at.x * cb - sa * matrix->at.y;
    dx1 = matrix->right.x * sa + cb * matrix->right.y;
    dy1 = matrix->up.x * sa + cb * matrix->up.y;
    dz1 = matrix->at.x * sa + cb * matrix->at.y;

    corner[3].v[0] = dx1 + position->x;
    corner[3].v[1] = dy1 + position->y;
    corner[3].v[2] = dz1 + position->z;
    corner[1].v[0] = -dx2 + position->x;
    corner[1].v[1] = -dy2 + position->y;
    corner[1].v[2] = -dz2 + position->z;
    corner[0].v[0] = -dx1 + position->x;
    corner[0].v[1] = -dy1 + position->y;
    corner[0].v[2] = -dz1 + position->z;
    corner[2].v[0] = dx2 + position->x;
    corner[2].v[1] = dy2 + position->y;
    corner[2].v[2] = dz2 + position->z;

    FLASH_QUAD_VERTEX(vertices, tp, u0, v0, &corner[3]);
    vertices++;
    FLASH_QUAD_VERTEX(vertices, tp, u1, v0, &corner[2]);
    vertices++;
    FLASH_QUAD_VERTEX(vertices, tp, u1, v1, &corner[0]);
    vertices++;
    FLASH_QUAD_VERTEX(vertices, tp, u0, v0, &corner[3]);
    vertices++;
    FLASH_QUAD_VERTEX(vertices, tp, u1, v1, &corner[0]);
    vertices++;
    FLASH_QUAD_VERTEX(vertices, tp, u0, v1, &corner[1]);
}

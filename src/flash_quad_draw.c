/* flash_quad_draw 0x1bdb00: byte for byte the original's (match_check.py: MATCH).
 * Draws one billboarded quad of the effects' atlas as six immediate-mode vertices (two triangles) for
 * flashes_draw. The quad is a diamond around position: its corners are position plus and minus two half axes
 * taken from the first two columns of the camera matrix, each scaled by size times the sine and cosine of the
 * spin angle (both zero/one when the angle is 0 or below), so the quad turns with the angle (verified: the
 * sin_table / cos_table lookups by angle & 0x7ff and the matrix loads). The tint floats are the colour, 0 to
 * 255 each, taken as bytes (verified: the truncations and byte stores); the four atlas corners are u0,v0 /
 * u1,v0 / u1,v1 / u0,v1 (verified: the recorded floats' offsets). The vertices go to the caller's 0x24-byte
 * immediate-mode records, position at +0x00, colour bytes at +0x0c, u at +0x1c and v at +0x20 (verified:
 * the stores); 6 records, one after the other. */
#include "burst.h"
#include "renderware.h"

/* nudge: RenderWare's RwIm3DVertexSetRGBA and RwIm3DVertexSetPos macro shapes (separate do/while(0)
 * blocks without an outer wrapper) keep each vertex's u/v stores ahead of its position copy. */
#define SET_RGBA(out, tint) do { \
    unsigned char *c = (out)->colour; \
    c[0] = (unsigned char)(tint)->v[0]; \
    c[1] = (unsigned char)(tint)->v[1]; \
    c[2] = (unsigned char)(tint)->v[2]; \
    c[3] = (unsigned char)(tint)->v[3]; \
} while (0)

#define SET_POS(out, corner) do { \
    RwV3d copy; \
    copy.x = (corner)->v[0]; \
    copy.y = (corner)->v[1]; \
    copy.z = (corner)->v[2]; \
    (out)->position = copy; \
} while (0)

#define FLASH_QUAD_VERTEX(out, tint, ua, va, corner) \
    SET_RGBA(out, tint); \
    (out)->u = ua; \
    (out)->v = va; \
    SET_POS(out, corner)

void flash_quad_draw(Im3DVertex *vertices, int spin, RwV3d *position, Vec4f *colour,
                     float size, float u0, float v0, float u1, float v1, RwMatrix *matrix)
{
    Vec4f tint;                /* the colour, copied so a vertex write cannot change the ones after it */
    Vec4f *tp = &tint;
    Vec4f corner[4];           /* four corners kept 16 bytes apart, fourth float unused */
    float sa;
    float cb;
    float dx1, dy1, dz1, dx2, dy2, dz2;

    *tp = *colour;
    if (spin > 0) {
        cb = size * cos_table[spin & TURN_MASK];
        sa = size * sin_table[spin & TURN_MASK];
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

    corner[2].v[0] = dx2 + position->x;
    corner[2].v[1] = dy2 + position->y;
    corner[2].v[2] = dz2 + position->z;
    corner[1].v[0] = -dx2 + position->x;
    corner[1].v[1] = -dy2 + position->y;
    corner[1].v[2] = -dz2 + position->z;
    corner[0].v[0] = -dx1 + position->x;
    corner[0].v[1] = -dy1 + position->y;
    corner[0].v[2] = -dz1 + position->z;
    corner[3].v[0] = dx1 + position->x;
    corner[3].v[1] = dy1 + position->y;
    corner[3].v[2] = dz1 + position->z;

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

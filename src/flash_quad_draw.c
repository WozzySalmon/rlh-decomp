/* flash_quad_draw 0x1bdb00: draws one billboarded quad of the effects' atlas as six immediate-mode vertices
 * (two triangles) for flashes_draw. The quad is a diamond around position: its corners are position plus and
 * minus two half axes taken from the first two columns of the camera matrix, each scaled by size times the
 * sine and cosine of the spin angle (both zero/one when the angle is 0 or below), so the quad turns with the
 * angle (verified: the sin_table / cos_table lookups by angle & 0x7ff and the matrix loads).
 * The tint floats are the colour, 0 to 255 each, taken as bytes (verified: the truncations and byte stores);
 * the four atlas corners are u0,v0 / u1,v0 / u1,v1 / u0,v1 (verified: the recorded floats' offsets).
 * The vertices go to the caller's 0x24-byte immediate-mode records, position at +0x00, colour bytes at +0x0c,
 * u at +0x1c and v at +0x20 (verified: the stores); 6 records, one after the other.
 */
#include "burst.h"
#include "renderware.h"

/* Writes one immediate-mode vertex: the colour bytes (from the tint, 0 to 255 each), u and v, then the
 * position, which goes through a temporary as a 12-byte copy (verified: the ldl/ldr pair). */
static inline void flash_quad_vertex(Im3DVertex *out, float *tint, float u, float vv, Vec4f *corner)
{
    RwV3d copy;

    out->colour[0] = (unsigned char)tint[0];
    out->colour[1] = (unsigned char)tint[1];
    out->colour[2] = (unsigned char)tint[2];
    out->colour[3] = (unsigned char)tint[3];
    out->u = u;
    out->v = vv;
    copy.x = corner->v[0];
    copy.y = corner->v[1];
    copy.z = corner->v[2];
    out->position = copy;
}

void flash_quad_draw(Im3DVertex *vertices, int spin, RwV3d *position, Vec4f *colour,
                     float size, float u0, float v0, float u1, float v1, RwMatrix *matrix)
{
    Vec4f tint = *colour;      /* the colour, copied so a vertex write cannot change the ones after it */
    Vec4f corner[4];           /* the four corners; the original keeps them 16 bytes apart, a fourth float unused */
    float sa;
    float cb;
    float dx1;
    float dy1;
    float dz1;
    float dx2;
    float dy2;
    float dz2;
    Im3DVertex *v;

    if (spin > 0) {
        sa = size * sin_table[spin & TURN_MASK];
        cb = size * cos_table[spin & TURN_MASK];
    } else {
        sa = 0.0f;
        cb = size;
    }

    dx1 = matrix->right.x * sa + matrix->right.y * cb;
    dy1 = matrix->up.x * sa + matrix->up.y * cb;
    dz1 = matrix->at.x * sa + matrix->at.y * cb;
    dx2 = matrix->right.x * cb - matrix->right.y * sa;
    dy2 = matrix->up.x * cb - matrix->up.y * sa;
    dz2 = matrix->at.x * cb - matrix->at.y * sa;

    corner[0].v[0] = position->x - dx1;
    corner[0].v[1] = position->y - dy1;
    corner[0].v[2] = position->z - dz1;
    corner[1].v[0] = position->x - dx2;
    corner[1].v[1] = position->y - dy2;
    corner[1].v[2] = position->z - dz2;
    corner[2].v[0] = position->x + dx2;
    corner[2].v[1] = position->y + dy2;
    corner[2].v[2] = position->z + dz2;
    corner[3].v[0] = position->x + dx1;
    corner[3].v[1] = position->y + dy1;
    corner[3].v[2] = position->z + dz1;

    v = vertices;
    flash_quad_vertex(v, tint.v, u0, v0, &corner[3]);
    v++;
    flash_quad_vertex(v, tint.v, u1, v0, &corner[2]);
    v++;
    flash_quad_vertex(v, tint.v, u1, v1, &corner[0]);
    v++;
    flash_quad_vertex(v, tint.v, u0, v0, &corner[3]);
    v++;
    flash_quad_vertex(v, tint.v, u1, v1, &corner[0]);
    v++;
    flash_quad_vertex(v, tint.v, u0, v1, &corner[1]);
}

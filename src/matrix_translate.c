/* matrix_translate 0x1b91a0: byte for byte the original's (match_check.py: MATCH, 2026-11-12, the in-place path
 * written as the fall-through after 'if (out != in) { ...; return; }', and the 64-byte copy through a locally
 * declared 8-aligned view of the matrix, so it copies with ld/sd pairs as the original does).
 * Out = in with (x, y, z) added to its position
 * (in the world frame). out may be in. */
#include "maths.h"

/* The same 64 bytes, 8-aligned: the original copies them with ld/sd pairs. */
typedef struct { long align8[0]; RwMatrix m; } AlignedMatrix;

void matrix_translate(RwMatrix *out, RwMatrix *in, float x, float y, float z)
{
    if (out != in) {
        *(AlignedMatrix *)out = *(AlignedMatrix *)in;
        out->pos.x = in->pos.x + x;
        out->pos.y = in->pos.y + y;
        out->pos.z = in->pos.z + z;
        return;
    }
    out->pos.x = out->pos.x + x;
    out->pos.y = out->pos.y + y;
    out->pos.z = out->pos.z + z;
}

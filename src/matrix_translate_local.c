/* matrix_translate_local 0x1b9238: byte for byte the original's (match_check.py: MATCH, 2026-11-13, the 64-byte
 * copy through an 8-aligned view of the matrix (ld/sd), the scratch built from the matrix base rather than its pos
 * member, and the four fourth-words copied with lwc1/swc1 as the original does).
 * Out = in with (x, y, z) moved along its own rows: pos += x right + y up
 * + z at. When out is in, the new position is built in the shared scratch
 * matrix's position first (verified: left there in memory), then copied.
 * The not-equal branch then copies each row's fourth word again as it
 * stands (verified: the original's four lwc1/swc1 pairs at the end). */
#include "maths.h"
#include "path.h"

/* The same 64 bytes, 8-aligned: the original copies them with ld/sd pairs. */
typedef struct { long align8[0]; RwMatrix m; } AlignedMatrix;

void matrix_translate_local(RwMatrix *out, RwMatrix *in, float x, float y, float z)
{
    float *o = (float *)out;
    float *m = (float *)in;

    if (out != in) {
        *(AlignedMatrix *)out = *(AlignedMatrix *)in;
        out->pos.x = in->right.x * x + in->up.x * y + in->at.x * z + in->pos.x;
        out->pos.y = in->right.y * x + in->up.y * y + in->at.y * z + in->pos.y;
        out->pos.z = in->right.z * x + in->up.z * y + in->at.z * z + in->pos.z;
        o[3] = m[3];
        o[7] = m[7];
        o[11] = m[11];
        o[15] = m[15];
    } else {
        RwMatrix *t = &matrix_turn_scratch;

        t->pos.x = out->right.x * x + out->up.x * y + out->at.x * z + out->pos.x;
        t->pos.y = out->right.y * x + out->up.y * y + out->at.y * z + out->pos.y;
        t->pos.z = out->right.z * x + out->up.z * y + out->at.z * z + out->pos.z;
        out->pos.x = t->pos.x;
        out->pos.y = t->pos.y;
        out->pos.z = t->pos.z;
    }
}

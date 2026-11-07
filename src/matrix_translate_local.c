/* matrix_translate_local 0x1b9238: out = in with (x, y, z) moved along its
 * own rows: pos += x right + y up + z at. When out is in, the new position
 * is built in the shared scratch matrix's position first (verified: left
 * there in memory), then copied. */
#include "maths.h"
#include "path.h"

void matrix_translate_local(RwMatrix *out, RwMatrix *in, float x, float y, float z)
{
    if (out != in) {
        *out = *in;
        out->pos.x = in->right.x * x + in->up.x * y + in->at.x * z + in->pos.x;
        out->pos.y = in->right.y * x + in->up.y * y + in->at.y * z + in->pos.y;
        out->pos.z = in->right.z * x + in->up.z * y + in->at.z * z + in->pos.z;
    } else {
        RwV3d *t = &matrix_turn_scratch.pos;

        t->x = out->right.x * x + out->up.x * y + out->at.x * z + out->pos.x;
        t->y = out->right.y * x + out->up.y * y + out->at.y * z + out->pos.y;
        t->z = out->right.z * x + out->up.z * y + out->at.z * z + out->pos.z;
        out->pos.x = t->x;
        out->pos.y = t->y;
        out->pos.z = t->z;
    }
}

/* matrix_translate 0x1b91a0: out = in with (x, y, z) added to its position
 * (in the world frame). out may be in. */
#include "maths.h"

void matrix_translate(RwMatrix *out, RwMatrix *in, float x, float y, float z)
{
    if (out != in)
        *out = *in;
    out->pos.x = in->pos.x + x;
    out->pos.y = in->pos.y + y;
    out->pos.z = in->pos.z + z;
}

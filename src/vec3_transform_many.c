/* vec3_transform_many 0x1b94e8: count vectors (16 bytes apart) rotated by
 * the matrix's rows (no position): out = x right + y up + z at. */
#include "maths.h"

void vec3_transform_many(RwMatrix *m, float *out, float *in, unsigned int count)
{
    while (count-- != 0) {
        float x = in[0], y = in[1], z = in[2];

        out[0] = x * m->right.x + y * m->up.x + z * m->at.x;
        out[1] = x * m->right.y + y * m->up.y + z * m->at.y;
        out[2] = x * m->right.z + y * m->up.z + z * m->at.z;
        in += 4;
        out += 4;
    }
}

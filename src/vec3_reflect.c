/* vec3_reflect 0x1b96e8: out = n + 2 v (-n . v): v's mirror about n. */
#include "maths.h"

void vec3_reflect(RwV3d *out, RwV3d *v, RwV3d *n)
{
    float d = -n->x * v->x + -n->y * v->y + -n->z * v->z;
    float px = v->x * d, py = v->y * d, pz = v->z * d;

    out->z = (pz + pz) + n->z;
    out->y = (py + py) + n->y;
    out->x = (px + px) + n->x;
}

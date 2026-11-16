/* vec3_bounce_off_plane 0x1b9778: out = v + (2 - k) n (-(n . v)): a velocity bounced off a surface normal with
 * restitution k (verified: the normal is a1, the velocity a2). */
#include "maths.h"

RwV3d *vec3_bounce_off_plane(RwV3d *out, RwV3d *normal, RwV3d *v, float k)
{
    float d = -v->x * normal->x + -v->y * normal->y + -v->z * normal->z;
    float f = 2.0f - k;

    out->z = f * (normal->z * d) + v->z;
    out->x = f * (normal->x * d) + v->x;
    out->y = f * (normal->y * d) + v->y;
    return out;
}

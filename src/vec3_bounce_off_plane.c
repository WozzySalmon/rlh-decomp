/* vec3_bounce_off_plane 0x1b9778: byte for byte the original's (match_check.py: MATCH, 2026-11-16, since caching
 * v's components in float locals keeps them in $f8/$f9 the way the original does, and the nd then fnd locals give
 * the original's two dead stack vectors).
 * Out = v + (2 - k) n (-(n . v)): a velocity bounced off a surface normal with
 * restitution k (verified: the normal is a1, the velocity a2). */
#include "maths.h"

RwV3d *vec3_bounce_off_plane(RwV3d *out, RwV3d *normal, RwV3d *v, float k)
{
    float vx = v->x, vy = v->y, vz = v->z;
    float d = -v->x * normal->x + -v->y * normal->y + -v->z * normal->z;
    float f = 2.0f - k;
    RwV3d nd, fnd;

    nd.x = normal->x * d;
    nd.y = normal->y * d;
    nd.z = normal->z * d;
    fnd.z = f * nd.z;
    fnd.y = f * nd.y;
    fnd.x = f * nd.x;
    out->z = fnd.z + vz;
    out->y = fnd.y + vy;
    out->x = fnd.x + vx;
    return out;
}

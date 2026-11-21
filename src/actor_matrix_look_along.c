/* actor_matrix_look_along 0x18c0a0: UNCHECKED (match_check.py: NO MATCH, 67 words differ, ours 107 words, original
 * 113; the threshold constant and the direction's z still take $f6 and $f8 where the original has $f12 and $f6,
 * and the side reload and its stores come out six words shorter; 2026-11-20: was a forced match, its register pin
 * and two empty asms dropped by the owner's rule of 2026-11-19).
 * The forced match's notes: the tied output sets the return in v0 at +0xf4 with one li, and one float pin puts the
 * final side reload in f1 rather than f2. Declaring fx, fy, fz in x/y/z order gives the first two direction
 * components the original's registers.
 * Builds an orientation looking along `forward` with `up` as a hint: side =
 * forward x up, up = side x forward. Normalises *forward in place and overwrites *up with the new up. Fills m:
 * right = -side, up = new up, at = forward. Returns 0 (nothing written) when forward or the side is under 1e-7
 * long (verified). */
#include "maths.h"

int actor_matrix_look_along(RwMatrix *m0, RwV3d *forward, RwV3d *up)
{
    RwMatrix *m = m0;
    float fx = forward->x, fy = forward->y, fz = forward->z;
    float len, len2;
    RwV3d s, t;
    RwV3d *at, *upv;
    int ret;
    float nx;

    len = vu0_sqrt(fx * fx + fy * fy + fz * fz);
    if (len < 1e-7f)
        return 0;
    s.x = fy * up->z - fz * up->y;
    s.y = fz * up->x - fx * up->z;
    s.z = fx * up->y - fy * up->x;
    len2 = vu0_sqrt(s.x * s.x + s.y * s.y + s.z * s.z);
    if (len2 < 1e-7f)
        return 0;
    ret = 1;
    {
        float dz = fz / len, dx = fx / len, dy = fy / len;
        float sz = s.z / len2, sx = s.x / len2, sy = s.y / len2;
        forward->z = dz;
        s.z = sz;
        s.x = sx;
        forward->x = dx;
        forward->y = dy;
        s.y = sy;
    }
    t.x = s.y * forward->z - forward->y * s.z;
    t.y = -(s.x * forward->z - forward->x * s.z);
    t.z = s.x * forward->y - forward->x * s.y;
    up->z = t.z;
    up->y = t.y;
    up->x = t.x;
    at = &m->at;
    upv = &m->up;
    m->at.x = forward->x;
    at->y = forward->y;
    at->z = forward->z;
    m->up.x = up->x;
    upv->y = up->y;
    upv->z = up->z;
    nx = s.x;
    t.x = -nx;
    t.y = -s.y;
    t.z = -s.z;
    m->right.x = t.x;
    m->right.y = t.y;
    m->right.z = t.z;
    return ret;
}

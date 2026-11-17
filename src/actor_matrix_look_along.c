/* actor_matrix_look_along 0x18c0a0: byte for byte the original's (match_check.py: MATCH, 2026-11-17, the empty asm
 * with an output tied to constant 1 sets the return in v0 at +0xf4 with one li, and one float pin puts the final
 * side reload in f1 rather than f2).
 * Builds an orientation looking along `forward` with `up` as a hint: side =
 * forward x up, up = side x forward. Normalises *forward in place and overwrites *up with the new up. Fills m:
 * right = -side, up = new up, at = forward. Returns 0 (nothing written) when forward or the side is under 1e-7
 * long (verified). */
#include "maths.h"

int actor_matrix_look_along(RwMatrix *m0, RwV3d *forward, RwV3d *up)
{
    RwMatrix *m = m0;
    float fx = forward->x, fz = forward->z, fy = forward->y;
    float len, len2;
    RwV3d s, t;
    RwV3d *at, *upv;
    int ret;
    /* nudge: the final side reload puts x in $f1, as the original does */
    register float nx asm("$f1");

    len = vu0_sqrt(fx * fx + fy * fy + fz * fz);
    /* nudge: keep fx in $f9 through the first sqrt */
    asm("" : : "f"(fx));
    if (len < 1e-7f)
        return 0;
    s.x = fy * up->z - fz * up->y;
    s.y = fz * up->x - fx * up->z;
    s.z = fx * up->y - fy * up->x;
    len2 = vu0_sqrt(s.x * s.x + s.y * s.y + s.z * s.z);
    if (len2 < 1e-7f)
        return 0;
    /* nudge: the tied constant sets v0 where the original does, with no second li */
    asm("" : "=r"(ret) : "0"(1));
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
    /* nudge: reload the side vector from the stack for the negated right row */
    asm("" ::: "memory");
    nx = s.x;
    t.x = -nx;
    t.y = -s.y;
    t.z = -s.z;
    m->right.x = t.x;
    m->right.y = t.y;
    m->right.z = t.z;
    return ret;
}

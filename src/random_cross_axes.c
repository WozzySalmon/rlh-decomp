/* random_cross_axes 0x1de968: Two unit vectors a and b perpendicular to `dir` and to each other: a = dir x (a random
 * vector), b = dir x a, redrawn while the random vector's squared length is under 1e-6; both normalised on VU0.
 * (verified)
 * Written this way to match: the three rand() values sit in a local vector r, the cross products come before len2, and
 * the VU0 buffer is filled and read through a pointer while the asm names the array (the same shape as
 * random_perpendicular_basis). */
#include "maths.h"
#include "system.h"

void random_cross_axes(RwV3d *dir, RwV3d *a, RwV3d *b)
{
    RwV3d r;
    float len2;
    float t[4] __attribute__((aligned(16)));
    float *d;

    do {
        r.x = (float)rand();
        r.y = (float)rand();
        r.z = (float)rand();
        a->x = dir->y * r.z - dir->z * r.y;
        a->y = dir->z * r.x - dir->x * r.z;
        a->z = dir->x * r.y - dir->y * r.x;
        len2 = (r.x * r.x + r.y * r.y) + r.z * r.z;
    } while ((double)len2 < 1e-6);
    b->x = dir->y * a->z - dir->z * a->y;
    b->y = dir->z * a->x - dir->x * a->z;
    b->z = dir->x * a->y - dir->y * a->x;
    d = t;
    d[0] = b->x; d[1] = b->y; d[2] = b->z;
    vu0_normalize_in_place(t);
    b->x = d[0]; b->y = d[1]; b->z = d[2];
    d[0] = a->x; d[1] = a->y; d[2] = a->z;
    vu0_normalize_in_place(t);
    a->x = d[0]; a->y = d[1]; a->z = d[2];
}

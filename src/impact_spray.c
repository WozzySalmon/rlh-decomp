/* impact_spray 0x1c30f8: a spray of `count` coloured particles from `position`, thrown around the direction `dir` within a cone of `degrees` (the cone of impact_spread_vectors, inlined here, scaled by the direction's length), then a short flash burst at the spot. */
#include "fx.h"
#include "burst.h"
#include "explosion.h"
#include "rand.h"
#include "system.h"

static void normalize_in_place(RwV3d *v)
{
    float t[4] __attribute__((aligned(16)));

    t[0] = v->x; t[1] = v->y; t[2] = v->z;
    __asm__ __volatile__(
        "lqc2 $vf5, %0\n\t"
        "vmul.xyz $vf4, $vf5, $vf5\n\t"
        "vaddy.x $vf4, $vf4, $vf4\n\t"
        "vaddz.x $vf4, $vf4, $vf4\n\t"
        "vrsqrt Q, $vf0w, $vf4x\n\t"
        "vwaitq\n\t"
        "vmulq.xyz $vf5, $vf5, Q\n\t"
        "vnop\n\t"
        "sqc2 $vf5, %0\n\t"
        : "+m"(t));
    v->x = t[0]; v->y = t[1]; v->z = t[2];
}

void impact_spray(float degrees, RwV3d *position, RwV3d *dir, int count)
{
    Vec4f rates;
    RwV3d origin, a, b, accel, zero;
    float rx, ry, rz, len2, scale;
    int handle, i;

    memset(&rates, 0, 16);
    rates.v[3] = -8.5f;
    origin.x = position->x;
    origin.y = position->y;
    origin.z = position->z;
    origin.x = origin.x + rand_bell() * 0.1f;
    origin.y = origin.y + rand_bell() * 0.1f;
    origin.z = origin.z + rand_bell() * 0.1f;
    do {
        rx = (float)rand();
        ry = (float)rand();
        rz = (float)rand();
        len2 = (rx * rx + ry * ry) + rz * rz;
        a.x = dir->y * rz - dir->z * ry;
        a.y = dir->z * rx - dir->x * rz;
        a.z = dir->x * ry - dir->y * rx;
    } while ((double)len2 < 1e-6);
    b.x = dir->y * a.z - dir->z * a.y;
    b.y = dir->z * a.x - dir->x * a.z;
    b.z = dir->x * a.y - dir->y * a.x;
    scale = fpu_sqrt(dir->x * dir->x + dir->y * dir->y + dir->z * dir->z)
            * sin_table[(int)(degrees * 2048.0f / 360.0f) & TURN_MASK];
    normalize_in_place(&a);
    normalize_in_place(&b);
    a.x *= scale; a.y *= scale; a.z *= scale;
    b.x *= scale; b.y *= scale; b.z *= scale;
    accel.x = 0.0f;
    accel.y = -2.4525f;
    accel.z = 0.0f;
    impact_spray_colour[3] = 255.0f;
    handle = particle_burst_alloc(count, &accel, &rates, 0.0f, 0.75f, 0.25f, 0.0f, 0.05f);
    for (i = 0; i < count; i++) {
        int angle = rand_angle();
        float k = rand_float_range(0.9f, 1.1f);
        Vec4f colour;
        RwV3d vel;
        float s, c;

        colour = *(Vec4f *)impact_spray_colour;
        vel = *dir;
        colour.v[0] *= rand_bell() * 0.75f + 1.0f;
        colour.v[1] *= rand_bell() * 0.75f + 1.0f;
        colour.v[2] *= rand_bell() * 0.75f + 1.0f;
        s = sin_table[angle & TURN_MASK];
        c = cos_table[angle & TURN_MASK];
        vel.y = (vel.y + (a.y * c + b.y * s) * k) * k + 0.5f;
        vel.z = (vel.z + (a.z * c + b.z * s) * k) * k;
        vel.x = (vel.x + (a.x * c + b.x * s) * k) * k;
        particle_burst_add(handle, &origin, &vel, &colour, 0, 0.01f, 0.0f, 0.0f, 0.0f, 0.0f);
    }
    zero.x = 0.0f;
    zero.y = 0.0f;
    zero.z = 0.0f;
    handle = particle_burst_create(1, &zero, &rates, 0x33, 0x14, 6, zero.x, 0.2f);
    particle_burst_add(handle, &origin, &zero, (Vec4f *)impact_spray_colour, 0, 0.15f, 0.0f, 0.0f, 0.0f, 0.0f);
}

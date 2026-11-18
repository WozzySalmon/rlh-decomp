/* particle_trail_emit 0x1c3e80: adds `count` particles to the trail burst `handle` along one update (1/30 s): each
 * starts where the moving point is at its fraction of the step (position and velocity advanced by the
 * acceleration), with a random velocity across the direction of travel scaled by its length, a random spin and the
 * trail colour range's start colour. */
#include "ammo.h"
#include "burst.h"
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
        : "=m"(*(Vec4f *)t) : "0"(*(Vec4f *)t));
    v->x = t[0]; v->y = t[1]; v->z = t[2];
}

void particle_trail_emit(int handle, RwV3d *position, RwV3d *velocity, RwV3d *accel, int count, float f12, float f13, float f14)
{
    RwV3d vel, pos, a, b, v;
    float rx, ry, rz, len2, length, dt, t, size_rate;
    int i;

    vel.x = velocity->x;
    vel.y = velocity->y;
    vel.z = velocity->z;
    pos.x = position->x;
    pos.y = position->y;
    pos.z = position->z;
    dt = 0.033333335f / (float)count;
    length = vu0_vec3_length(&vel);
    do {
        rx = (float)rand();
        ry = (float)rand();
        rz = (float)rand();
        len2 = (rx * rx + ry * ry) + rz * rz;
        a.x = velocity->y * rz - velocity->z * ry;
        a.y = velocity->z * rx - velocity->x * rz;
        a.z = velocity->x * ry - velocity->y * rx;
    } while ((double)len2 < 1e-6);
    b.x = velocity->y * a.z - velocity->z * a.y;
    b.y = velocity->z * a.x - velocity->x * a.z;
    b.z = velocity->x * a.y - velocity->y * a.x;
    normalize_in_place(&b);
    normalize_in_place(&a);
    t = f13;
    size_rate = f14 * dt;
    for (i = 0; i < count; i++) {
        Vec4f colour;
        float grow, shrink, kick, s, c, r, half, f12_out, f13_out, f14_out, scatter, spin;
        int angle;

        colour = *(Vec4f *)particle_colour_range_a;
        grow = rand_bell() * 0.5f + 1.0f;
        angle = rand_angle();
        r = rand_float_range(0.125f, 1.0f);
        f13_out = f14 * grow;
        f12_out = t * grow;
        scatter = r * length;
        t = t + size_rate;
        scatter = scatter * dt;
        shrink = rand_bell() * 0.1f + 1.0f;
        s = sin_table[angle & TURN_MASK];
        c = cos_table[angle & TURN_MASK];
        v.x = (a.x * c + b.x * s) * scatter;
        f14_out = -f12 * shrink;
        kick = rand_bell() * f14;
        kick = kick + kick;
        v.y = (a.y * c + b.y * s) * scatter + kick;
        v.z = (a.z * c + b.z * s) * scatter;
        spin = rand_float_range(-360.0f, 360.0f);
        particle_burst_add(handle, &pos, &v, f12_out, &colour, f13_out, f14_out, spin, rand_bell() * 30.0f, 0);
        half = dt * 0.5f;
        half = half * dt;
        pos.x = pos.x + (dt * vel.x + half * accel->x);
        pos.y = pos.y + (dt * vel.y + half * accel->y);
        pos.z = pos.z + (dt * vel.z + half * accel->z);
        vel.x = vel.x + dt * accel->x;
        vel.y = vel.y + dt * accel->y;
        vel.z = vel.z + dt * accel->z;
    }
}

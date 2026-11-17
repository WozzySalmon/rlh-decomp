/* particle_missile_exhaust 0x1c37b0: UNCHECKED (match_check.py: NO MATCH, 304 words differ, ours 369 words, original 368; the statements and the stack slots are the original's (a at sp+32, b at sp+48, the zero vector at sp+64, axis at sp+80, colour at sp+96, vel at sp+112, pos at sp+128) and position is s7 with the burst and the loop counter in s2 as the original has them, but the inlined normalize scratch sits at sp+144 where the original reuses the zero vector's slot sp+64, the prologue saves s0 after ra where the original saves it before, the colour-rate block builds the two ranges with a third lui, and the loads inside each block are scheduled in another order).
 * The stack slots are the original's (verified from its words): a at sp+32, b at sp+48, the zero vector at sp+64,
 * axis at sp+80, colour at sp+96, vel at sp+112 and pos at sp+128, so the locals are declared in that order, and the
 * burst is a second name for handle, as the original writes it (it copies handle to a local before the `handle < 0`
 * test and keeps the parameter's register for the loop counter).
 * adds `count` exhaust particles at `position` along `direction` into burst `handle`, making the burst first when
 * `handle` is negative (a burst of int(30 count life + 0.5) particles whose colour steps are the colour range's
 * end minus start per `life`). A random vector perpendicular to the direction is found as particle_trail_emit does
 * (random vectors until their cross product with the direction is not tiny), a second one is the direction crossed
 * with it, both are made unit length and scaled by |direction| sin(cone); the cone's axis part is direction x
 * cos(cone). Each particle takes a random angle, a random radius in 0.125 to 1 and a random distance along the
 * direction up to 1/30, and starts at position + that distance x direction, with velocity axis part + radius x (a
 * cos + b sin of its angle), the trail's start colour, and the sizes `size` and `size_rate` (verified from the
 * words; the names are the port's note, roles inferred). Returns the burst. */
#include "ammo.h"
#include "fx.h"
#include "burst.h"
#include "maths.h"
#include "rand.h"
#include "system.h"

static __inline__ void normalize_in_place(RwV3d *v)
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

int particle_missile_exhaust(float cone, float life, float size, float size_rate, RwV3d *position, RwV3d *direction, int count, int handle)
{
    Vec4f rates;
    Vec4f tmp;   /* the colour steps first, then the random vector (rx, ry, rz) */
    SmokeTrailPoint a;
    SmokeTrailPoint axis;
    RwV3d zero;
    SmokeTrailPoint b;
    Vec4f colour;
    SmokeTrailPoint vel;
    SmokeTrailPoint pos;
    float len2, length, k, kcos, radius, along, c, s;
    int cap;
    int burst;
    int angle;
    int i;

    memset(&tmp, 0, sizeof(tmp));
    tmp.v[3] = (particle_colour_range_b[3] - particle_colour_range_a[3]) / life;
    tmp.v[0] = (particle_colour_range_b[0] - particle_colour_range_a[0]) / life;
    tmp.v[1] = (particle_colour_range_b[1] - particle_colour_range_a[1]) / life;
    tmp.v[2] = (particle_colour_range_b[2] - particle_colour_range_a[2]) / life;
    rates = tmp;
    do {
        tmp.v[0] = (float)rand();
        tmp.v[1] = (float)rand();
        tmp.v[2] = (float)rand();
        len2 = (tmp.v[0] * tmp.v[0] + tmp.v[1] * tmp.v[1]) + tmp.v[2] * tmp.v[2];
        a.pos.x = direction->y * tmp.v[2] - direction->z * tmp.v[1];
        a.pos.y = direction->z * tmp.v[0] - direction->x * tmp.v[2];
        a.pos.z = direction->x * tmp.v[1] - direction->y * tmp.v[0];
    } while ((double)len2 < 1e-6);
    b.pos.x = direction->y * a.pos.z - direction->z * a.pos.y;
    b.pos.y = direction->z * a.pos.x - direction->x * a.pos.z;
    b.pos.z = direction->x * a.pos.y - direction->y * a.pos.x;
    length = fpu_sqrt(direction->x * direction->x + direction->y * direction->y + direction->z * direction->z);
    angle = (int)(cone * 2048.0f / 360.0f) & TURN_MASK;
    k = length * sin_table[angle];
    normalize_in_place(&a.pos);
    normalize_in_place(&b.pos);
    a.pos.x = a.pos.x * k;
    a.pos.y = a.pos.y * k;
    a.pos.z = a.pos.z * k;
    b.pos.x = b.pos.x * k;
    b.pos.y = b.pos.y * k;
    b.pos.z = b.pos.z * k;
    kcos = cos_table[angle];   /* no length factor: the original multiplies the cosine (+0x32c) straight into the direction at +0x370..+0x380 (verified; was length * cos) */
    axis.pos.x = kcos * direction->x;
    axis.pos.y = kcos * direction->y;
    axis.pos.z = kcos * direction->z;
    cap = (int)((float)(30 * count) * life + 0.5f);
    zero.x = 0.0f;
    zero.y = 0.0f;
    zero.z = 0.0f;
    burst = handle;
    if (burst < 0)
        burst = particle_burst_alloc(cap, &zero, &rates, size_rate, life, 0.5f, zero.x, zero.x);
    for (i = 0; i < count; ) {
        i++;
        angle = rand_angle();
        radius = rand_float_range(0.125f, 1.0f);
        along = rand_float_range(0.0f, 0.033333335f);
        colour = *(Vec4f *)particle_colour_range_a;
        s = sin_table[angle & TURN_MASK];
        c = cos_table[angle & TURN_MASK];
        pos.pos.x = position->x + along * direction->x;
        pos.pos.y = position->y + along * direction->y;
        pos.pos.z = position->z + along * direction->z;
        vel.pos.x = axis.pos.x + (a.pos.x * s + b.pos.x * c) * radius;
        vel.pos.y = axis.pos.y + (a.pos.y * s + b.pos.y * c) * radius;
        vel.pos.z = axis.pos.z + (a.pos.z * s + b.pos.z * c) * radius;
        particle_burst_add(burst, &pos.pos, &vel.pos, size, &colour, size_rate, 0.1f, 0.0f, 0.0f, 0);
    }
    return burst;
}

/* particle_missile_exhaust 0x1c37b0: UNCHECKED (match_check.py: NO MATCH, 306 words differ, ours 367 words,
 * original 368; the same instruction sequence to within about 60 words, but the register allocation differs (the
 * original keeps position, the burst handle and the output vectors' addresses in s7, s2, s3, s4 to s6, and
 * addresses the two colour-range arrays from one lui each, ours uses a third) and a few loads and the sqrt check
 * are scheduled in other places; 2 more words off since particle_burst_add took the original's parameter order
 * (batch r103)).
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

int particle_missile_exhaust(RwV3d *position, RwV3d *direction, int count, int handle, float cone, float life, float size, float size_rate)
{
    Vec4f rates;
    Vec4f tmp;   /* the colour steps first, then the random vector (rx, ry, rz) */
    SmokeTrailPoint a, b;
    SmokeTrailPoint axis;
    Vec4f colour;
    SmokeTrailPoint vel;
    SmokeTrailPoint pos;
    float len2, length, k, kcos, radius, along, c, s;
    RwV3d zero;
    int cap;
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
    if (handle < 0)
        handle = particle_burst_alloc(cap, &zero, &rates, size_rate, life, 0.5f, zero.x, zero.x);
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
        particle_burst_add(handle, &pos.pos, &vel.pos, size, &colour, size_rate, 0.1f, 0.0f, 0.0f, 0);
    }
    return handle;
}

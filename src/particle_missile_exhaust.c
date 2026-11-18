/* particle_missile_exhaust 0x1c37b0: byte for byte the original's (match_check.py: MATCH, 2026-11-17, since
 * direction is read into locals after the sqrtf call, the 2048/360, 30 and size_rate values are pinned to their
 * registers, and a.pos is copied into the normalize slot before the sin_table load).
 * Adds `count` exhaust particles at `position` along `direction` into burst `handle`, making the burst first when
 * `handle` is negative (a burst of int(30 count life + 0.5) particles whose colour steps are the colour range's
 * end minus start per `life`). A random vector perpendicular to the direction is found as particle_trail_emit does
 * (random vectors until their cross product with the direction is not tiny), a second one is the direction crossed
 * with it, both are made unit length and scaled by |direction| sin(cone); the cone's axis part is direction x
 * cos(cone). Each particle takes a random angle, a random radius in 0.125 to 1 and a random distance along the
 * direction up to 1/30, and starts at position + that distance x direction, with velocity axis part + radius x (a
 * cos + b sin of its angle), the trail's start colour, and the sizes `size` and `size_rate` (verified from the
 * words; the names are the port's note, roles inferred). Returns the burst.
 * The particle loop multiplies the first perpendicular vector by the cosine table and the second by the sine
 * (verified: the original's load addresses at +0x434 and +0x440 are cos_table 0x360748 and sin_table 0x35e740),
 * so the radial velocity is a x cos + b x sin. The earlier src file had the two tables the other way round.
 * The match needs the register pins and the helper split marked with a nudge comment below. */
#include "ammo.h"
#include "fx.h"
#include "burst.h"
#include "maths.h"
#include "rand.h"
#include "system.h"

/* camera_vu0_normalize's instructions on values already copied into `slot`. */
static __inline__ void unit_vector_inplace(RwV3d *v, RwV3d *slot)
{
    __asm__ __volatile__(
        "lqc2 $vf5, 0(%0)\n\t"
        "vmul.xyz $vf4, $vf5, $vf5\n\t"
        "vaddy.x $vf4, $vf4, $vf4\n\t"
        "vaddz.x $vf4, $vf4, $vf4\n\t"
        "vrsqrt Q, $vf0w, $vf4x\n\t"
        "vwaitq\n\t"
        "vmulq.xyz $vf5, $vf5, Q\n\t"
        "vnop\n\t"
        "sqc2 $vf5, 0(%0)\n\t"
        : : "r"(slot) : "memory");
    v->x = slot->x;
    v->y = slot->y;
    v->z = slot->z;
}

/* camera_vu0_normalize's instructions on a copy of `v` in `slot`. */
static __inline__ void unit_vector(RwV3d *v, RwV3d *slot)
{
    slot->x = v->x;
    slot->y = v->y;
    slot->z = v->z;
    unit_vector_inplace(v, slot);
}

int particle_missile_exhaust(float cone, float life, float size, float size_rate, RwV3d *position, RwV3d *direction, int count, int handle)
{
    Vec4f rates;
    Vec4f tmp;   /* the colour steps first, then the random vector (rx, ry, rz) */
    SmokeTrailPoint a, b;
    SmokeTrailPoint zero;   /* the normalize's slot, then the burst's zero position */
    SmokeTrailPoint axis;
    Vec4f colour;
    SmokeTrailPoint vel;
    SmokeTrailPoint pos;
    SmokeTrailPoint off;    /* the along x direction step (written, then folded into pos) */
    float len2, length, k, kcos, radius, along, sn, cs;
    float dx, dy, dz;
        int cap;
    /* nudge: keeps the normalize slot's address in $16 across the calls, which is the register the original
     * holds it in. */
    register RwV3d *nz asm("$16");
    register RwV3d *dir asm("$17");
    register int hnd asm("$18");
    register int brst asm("$19");
    int angle;
    float turn;

    memset(&tmp, 0, sizeof(tmp));
    {
        /* nudge: pin the two range loads so the colour-step differences take the original's FPU registers. */
        register float b0 asm("$f2"), b3 asm("$f3");
        tmp.v[0] = ((b0 = particle_colour_range_b[0]) - particle_colour_range_a[0]) / life;
        tmp.v[1] = (particle_colour_range_b[1] - particle_colour_range_a[1]) / life;
        tmp.v[2] = (particle_colour_range_b[2] - particle_colour_range_a[2]) / life;
        tmp.v[3] = ((b3 = particle_colour_range_b[3]) - particle_colour_range_a[3]) / life;
    }
    rates = tmp;
    dir = direction;
    hnd = handle;
    do {
        tmp.v[0] = (float)rand();
        tmp.v[1] = (float)rand();
        tmp.v[2] = (float)rand();
        {
            /* nudge: these two cross products take the original's FPU registers. */
            register float zv asm("$f6"), xw asm("$f5");
            a.pos.x = dir->y * tmp.v[2] - (zv = dir->z * tmp.v[1]);
            a.pos.y = dir->z * tmp.v[0] - (xw = dir->x * tmp.v[2]);
        }
        a.pos.z = dir->x * tmp.v[1] - dir->y * tmp.v[0];
        {
            /* nudge: the squares take the original's FPU registers. */
            register float uu asm("$f4"), vv asm("$f7");
            len2 = ((uu = tmp.v[0] * tmp.v[0]) + (vv = tmp.v[1] * tmp.v[1])) + tmp.v[2] * tmp.v[2];
        }
    } while ((double)len2 < 1e-6);
    b.pos.x = dir->y * a.pos.z - dir->z * a.pos.y;
    b.pos.y = dir->z * a.pos.x - dir->x * a.pos.z;
    b.pos.z = dir->x * a.pos.y - dir->y * a.pos.x;
    length = sqrtf(dir->x * dir->x + dir->y * dir->y + dir->z * dir->z);
    dx = dir->x;
    dy = dir->y;
    dz = dir->z;
    {
        /* nudge: the 2048 and 360 constants take the original's $f1 and $f2. */
        register float c2048 asm("$f1"), c360 asm("$f2");
        turn = (cone * (c2048 = 2048.0f)) / (c360 = 360.0f);
    }
    angle = (int)turn & TURN_MASK;
    nz = &zero.pos;
    nz->x = a.pos.x;
    nz->y = a.pos.y;
    nz->z = a.pos.z;
    k = length * sin_table[angle];
    unit_vector_inplace(&a.pos, nz);
    unit_vector(&b.pos, nz);
    a.pos.x = a.pos.x * k;
    a.pos.y = a.pos.y * k;
    a.pos.z = a.pos.z * k;
    b.pos.x = b.pos.x * k;
    b.pos.y = b.pos.y * k;
    b.pos.z = b.pos.z * k;
    kcos = cos_table[angle];
    axis.pos.x = kcos * dx;
    axis.pos.y = kcos * dy;
    axis.pos.z = kcos * dz;
    {
        /* nudge: the 30 takes the original's $3. */
        register int n30 asm("$3");
        n30 = 30;
        cap = (int)((float)(n30 * count) * life + 0.5f);
    }
    zero.pos.x = 0.0f;
    zero.pos.y = 0.0f;
    zero.pos.z = 0.0f;
    brst = hnd;
    if (brst < 0) {
        /* nudge: the size_rate argument's move comes before the &rates one, as in the original. */
        register float sr asm("$f12");
        sr = size_rate;
        brst = particle_burst_alloc(cap, nz, &rates, sr, life, 0.5f, zero.pos.x, zero.pos.x);
    }
    for (hnd = 0; hnd < count; ) {
        register int a2 asm("$16");
        hnd++;
        a2 = rand_angle();
        radius = rand_float_range(0.125f, 1.0f);
        along = rand_float_range(0.0f, 0.033333335f);
        colour = *(Vec4f *)particle_colour_range_a;
        /* the original multiplies the first vector by the cosine and the second by the sine */
        cs = cos_table[a2 & TURN_MASK];
        sn = sin_table[a2 & TURN_MASK];
        off.pos.x = along * dir->x;
        off.pos.y = along * dir->y;
        off.pos.z = along * dir->z;
        pos.pos.x = position->x + off.pos.x;
        pos.pos.y = position->y + off.pos.y;
        pos.pos.z = position->z + off.pos.z;
        vel.pos.x = axis.pos.x + (a.pos.x * cs + b.pos.x * sn) * radius;
        vel.pos.y = axis.pos.y + (a.pos.y * cs + b.pos.y * sn) * radius;
        vel.pos.z = axis.pos.z + (a.pos.z * cs + b.pos.z * sn) * radius;
        particle_burst_add(brst, &pos.pos, &vel.pos, size, &colour, size_rate, 0.1f, 0.0f, 0.0f, 0);
    }
    return brst;
}

/* impact_spray 0x1c30f8: byte for byte the original's (match_check.py: MATCH, 2026-11-14, since the original's
 * shape: sqrtf written directly (one sqrt.s and its libm fallback), the 16-byte vec4s and rnd[4] that give its
 * frame, one VU0 buffer normalised twice through a pointer, the loop's Vec4f reused as the flash burst's zero
 * vector, and the cosine's table load before the sine's).
 * A spray of `count` coloured particles from `position`, thrown around the direction `dir` within a cone of
 * `degrees` (the cone of impact_spread_vectors, inlined here, scaled by the direction's length), then a short
 * flash burst at the spot. */
#include "fx.h"
#include "burst.h"
#include "explosion.h"
#include "rand.h"
#include "system.h"

/* A vector in a 16-byte slot, as this function's vectors are: the original's frame holds rnd (4 floats), a, b and the
 * normalise buffer at 16-byte steps, and it normalises the buffer with lqc2/sq, which needs the alignment (verified:
 * the whole function matches, so every slot is the original's). */
typedef struct Slot { RwV3d v; float pad; } Slot;

/* a 16-byte vector normalised on VU0 in place (lqc2, vmul, vaddy/vaddz, vrsqrt, vmulq, sqc2), as the original does inline (verified) */
#define NORMALISE(p) \
    __asm__ __volatile__( \
        "lqc2 $vf5, 0(%0)\n\t" \
        "vmul.xyz $vf4, $vf5, $vf5\n\t" \
        "vaddy.x $vf4, $vf4, $vf4\n\t" \
        "vaddz.x $vf4, $vf4, $vf4\n\t" \
        "vrsqrt Q, $vf0w, $vf4x\n\t" \
        "vwaitq\n\t" \
        "vmulq.xyz $vf5, $vf5, Q\n\t" \
        "vnop\n\t" \
        "sqc2 $vf5, 0(%0)" \
        : : "r"(p) : "memory")

void impact_spray(float degrees, RwV3d *position, RwV3d *dir, int count)
{
    Vec4f rates;
    RwV3d origin;
    float rnd[4] __attribute__((aligned(16)));
    RwV3d a __attribute__((aligned(16)));
    RwV3d b __attribute__((aligned(16)));
    Slot buf __attribute__((aligned(16)));   /* the VU0 normalise buffer, then the burst's acceleration */
    Vec4f colour;                            /* the spray colour, then the flash burst's zero vector */
    RwV3d vel;
    float len2, scale, zf;
    int handle, i;
    RwV3d *t;                                /* the buffer through a pointer, so its y/z are read and written as the original does */

    memset(&rates, 0, 16);
    rates.v[3] = -8.5f;
    origin.x = position->x;
    origin.y = position->y;
    origin.z = position->z;
    origin.x = origin.x + rand_bell() * 0.1f;
    origin.y = origin.y + rand_bell() * 0.1f;
    origin.z = origin.z + rand_bell() * 0.1f;
    t = &buf.v;
    do {
        rnd[0] = (float)rand();
        rnd[1] = (float)rand();
        rnd[2] = (float)rand();
        a.x = dir->y * rnd[2] - dir->z * rnd[1];
        a.y = dir->z * rnd[0] - dir->x * rnd[2];
        a.z = dir->x * rnd[1] - dir->y * rnd[0];
        len2 = (rnd[0] * rnd[0] + rnd[1] * rnd[1]) + rnd[2] * rnd[2];
    } while ((double)len2 < 1e-6);
    b.x = dir->y * a.z - dir->z * a.y;
    b.y = dir->z * a.x - dir->x * a.z;
    b.z = dir->x * a.y - dir->y * a.x;
    /* sqrtf written directly: the compiler gives the hardware sqrt.s and its libm fallback for a NaN (verified: one
     * sqrt.s and one jal sqrtf here; the fpu_sqrt helper puts two sqrt.s in the code) */
    scale = sqrtf(dir->x * dir->x + dir->y * dir->y + dir->z * dir->z)
            * sin_table[(int)(degrees * 2048.0f / 360.0f) & TURN_MASK];
    buf.v.x = a.x; t->y = a.y; t->z = a.z;
    NORMALISE(t);
    a.x = buf.v.x; a.y = t->y; a.z = t->z;
    buf.v.x = b.x; t->y = b.y; t->z = b.z;
    NORMALISE(t);
    b.x = buf.v.x; b.y = t->y; b.z = t->z;
    a.x *= scale; a.y *= scale; a.z *= scale;
    b.x *= scale; b.y *= scale; b.z *= scale;
    /* the burst's acceleration, in the slot the normalise used; the original passes its z (0.0) as the two size
     * arguments below (verified: both are loaded from that word) */
    buf.v.x = 0.0f;
    t->y = -2.4525f;
    buf.v.z = 0.0f;
    impact_spray_colour[3] = 255.0f;
    handle = particle_burst_alloc(count, t, buf.v.z, &rates, 0.75f, 0.25f, buf.v.z, 0.05f);
    for (i = 0; i < count; i++) {
        int angle = rand_angle();
        float k = rand_float_range(0.9f, 1.1f);
        float s, c;

        colour = *(Vec4f *)impact_spray_colour;
        vel.x = dir->x;
        vel.y = dir->y;
        vel.z = dir->z;
        colour.v[0] *= rand_bell() * 0.75f + 1.0f;
        colour.v[1] *= rand_bell() * 0.75f + 1.0f;
        colour.v[2] *= rand_bell() * 0.75f + 1.0f;
        c = cos_table[angle & TURN_MASK];   /* the original loads the cosine's slot first (verified: the order) */
        s = sin_table[angle & TURN_MASK];
        vel.y = (dir->y + (a.y * c + b.y * s) * k) * k + 0.5f;
        vel.x = (dir->x + (a.x * c + b.x * s) * k) * k;
        vel.z = (dir->z + (a.z * c + b.z * s) * k) * k;
        particle_burst_add(handle, &origin, &vel, 0.01f, &colour, 0.0f, 0.0f, 0.0f, 0.0f, 0);
    }
    /* the flash burst's zero vector: the original clears the loop's own Vec4f and keeps its x in a register across
     * particle_burst_create (verified: the stores to and the load from that slot) */
    colour.v[0] = 0.0f;
    colour.v[1] = 0.0f;
    colour.v[2] = 0.0f;
    zf = colour.v[0];
    handle = particle_burst_create(1, (RwV3d *)&colour, &rates, 0x33, 0x14, 6, zf, 0.2f);
    particle_burst_add(handle, &origin, (RwV3d *)&colour, 0.15f, (Vec4f *)impact_spray_colour,
                       zf, zf, zf, zf, 0);
}

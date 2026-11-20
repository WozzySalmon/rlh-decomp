/* impact_random_perpendicular_pair 0x1c2db8: UNCHECKED (match_check.py: NO MATCH, 37 words differ, ours 133 words,
 * original 133; without the opaque buffer pointer GCC's alias analysis lets the y and z copies move above the
 * second vector's stores and the floats take other registers; 2026-11-20: was a forced match, its register pin and
 * empty asm dropped by the owner's rule of 2026-11-19). The forced match's notes: both VU0 normalises are inlined
 * over one 16-byte buffer (a Slot pair: the random vector, then the buffer) whose y/z are reached through a
 * pointer pinned to s2 and made opaque by an empty asm after the loop, with b's y/z read into locals before the
 * copies, and len2 computed after a's stores.
 * Two unit vectors a and b perpendicular to `axis` and to each other: a = axis x (a random vector), b = axis x a;
 * both normalised on VU0. */
#include "fx.h"
#include "system.h"

typedef struct Slot { RwV3d v; float pad; } Slot;

#define NORMALISE(s) \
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
        : : "r"(s) : "memory")

void impact_random_perpendicular_pair(RwV3d *axis, RwV3d *a, RwV3d *b)
{
    Slot S[2] __attribute__((aligned(16)));
    float len2;
    RwV3d *t = &S[1].v;
    float ty, tz;

    do {
        S[0].v.x = (float)rand();
        S[0].v.y = (float)rand();
        S[0].v.z = (float)rand();
        a->x = axis->y * S[0].v.z - axis->z * S[0].v.y;
        a->y = axis->z * S[0].v.x - axis->x * S[0].v.z;
        a->z = axis->x * S[0].v.y - axis->y * S[0].v.x;
        len2 = (S[0].v.x * S[0].v.x + S[0].v.y * S[0].v.y) + S[0].v.z * S[0].v.z;
    } while ((double)len2 < 1e-6);
    b->x = axis->y * a->z - axis->z * a->y;
    b->y = axis->z * a->x - axis->x * a->z;
    b->z = axis->x * a->y - axis->y * a->x;
    ty = b->y; tz = b->z;
    S[1].v.x = b->x; t->y = ty; t->z = tz;
    NORMALISE(t);
    b->x = S[1].v.x; b->y = t->y; b->z = t->z;
    S[1].v.x = a->x; t->y = a->y; t->z = a->z;
    NORMALISE(t);
    a->x = S[1].v.x; a->y = t->y; a->z = t->z;
}

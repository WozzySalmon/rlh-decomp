/* catmull_rom_second_derivative 0x1d8ba0: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since
 * the three-component scale and add are inlined helpers writing 16-aligned stack temporaries, and the function
 * returns out (header: return type RwV3d *)).
 * The Catmull-Rom curve's second derivative at t, from four control points. (verified) */
#include "spline.h"

typedef struct V16 { RwV3d v; } V16 __attribute__((aligned(16)));

static __inline__ void scale3(RwV3d *r, float s, RwV3d *p)
{
    r->x = s * p->x;
    r->y = s * p->y;
    r->z = s * p->z;
}

static __inline__ void add3(RwV3d *r, RwV3d *a, RwV3d *b)
{
    r->x = a->x + b->x;
    r->y = a->y + b->y;
    r->z = a->z + b->z;
}

RwV3d *catmull_rom_second_derivative(RwV3d *out, RwV3d *p0, RwV3d *p1, RwV3d *p2, RwV3d *p3, float t)
{
    float b0 = t * -3.0f + 2.0f;
    float b1 = t * 9.0f - 5.0f;
    float b2 = t * -9.0f + 4.0f;
    float b3 = t * 3.0f - 1.0f;
    V16 s1, s0, t0, t1, t2, t3;

    scale3(&t0.v, b0, p0);
    scale3(&t1.v, b1, p1);
    add3(&s0.v, &t0.v, &t1.v);
    scale3(&t2.v, b2, p2);
    add3(&s1.v, &s0.v, &t2.v);
    scale3(&t3.v, b3, p3);
    add3(out, &s1.v, &t3.v);
    return out;
}

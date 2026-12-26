/* catmull_rom_second_derivative 0x1d8ba0: The Catmull-Rom curve's second derivative at t, from four control points.
 * (verified)
 * Written this way to match: the three-component scale and add are inlined helpers writing 16-aligned stack
 * temporaries, and the function returns out (header: return type RwV3d *). */
#include "spline.h"

RwV3d *catmull_rom_second_derivative(RwV3d *out, RwV3d *p0, RwV3d *p1, RwV3d *p2, RwV3d *p3, float t)
{
    float b0 = t * -3.0f + 2.0f;
    float b1 = t * 9.0f - 5.0f;
    float b2 = t * -9.0f + 4.0f;
    float b3 = t * 3.0f - 1.0f;
    PaddedVec s1, s0, t0, t1, t2, t3;

    times_vec3(&t0.v, p0, b0);
    times_vec3(&t1.v, p1, b1);
    add_vec3_each(&s0.v, &t0.v, &t1.v);
    times_vec3(&t2.v, p2, b2);
    add_vec3_each(&s1.v, &s0.v, &t2.v);
    times_vec3(&t3.v, p3, b3);
    add_vec3_each(out, &s1.v, &t3.v);
    return out;
}

/* vermin_orbit_offset 0x142628: steps a vermin's orbit angle (degrees, kept in 0..360) by 25 either way
 * (the sign from rand_bell; the signed step is stored in *step) and writes the offset
 * scale x (0.2 sin(angle) x side_axis + (1 + 0.2 |cos(angle)|) x main_axis) into `out`, which it
 * returns (verified from the disassembly). */
#include "vermin.h"
#include "maths.h"
#include "rand.h"

RwV3d *vermin_orbit_offset(RwV3d *out, RwV3d *main_axis, RwV3d *side_axis, float *angle, float *step, float *scale)
{
    float delta;
    float a;
    int idx;
    float s, c;
    float x, y, z;

    if (0.0f < rand_bell())
        delta = 25.0f;
    else
        delta = -25.0f;
    *step = delta;
    a = *angle + delta;
    *angle = a;
    if (a < 0.0f)
        *angle = a + 360.0f;
    else if (360.0f < a)
        *angle = a - 360.0f;
    idx = (int)(*angle * 2048.0f / 360.0f) & 0x7ff;
    s = sin_table[idx] * 0.2f;
    c = fabsf(cos_table[idx]) * 0.2f + 1.0f;
    z = s * side_axis->z + c * main_axis->z;
    x = s * side_axis->x + c * main_axis->x;
    y = s * side_axis->y + c * main_axis->y;
    out->z = *scale * z;
    out->x = *scale * x;
    out->y = *scale * y;
    return out;
}

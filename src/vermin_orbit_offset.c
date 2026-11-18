/* vermin_orbit_offset 0x142628: byte for byte the original's (match_check.py: MATCH, 2026-11-16, since the partial
 * sums are RwV3d locals and the result is stored x, y, z).
 * Steps a vermin's orbit angle (degrees, kept in 0..360) by 25 either way
 * (the sign from rand_bell; the signed step is stored in *step) and writes the offset
 * scale x (0.2 sin(angle) x side_axis + (1 + 0.2 |cos(angle)|) x main_axis) into `out`, which it
 * returns (verified from the disassembly). The partial sums are `RwV3d` locals (side, along, sum, result), as the
 * original's dead stack stores at 16/32/48(sp) show, and the result stores go x, y, z (x, z, y puts the scale
 * factor in the other register). */
#include "vermin.h"
#include "maths.h"
#include "rand.h"

RwV3d *vermin_orbit_offset(RwV3d *out, RwV3d *main_axis, RwV3d *side_axis, float *angle, float *step, float *scale)
{
    float delta;
    float a;
    int idx;
    float s, c;
    RwV3d result;
    RwV3d sum;
    RwV3d side;
    RwV3d along;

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
    side.x = s * side_axis->x;
    side.y = s * side_axis->y;
    side.z = s * side_axis->z;
    along.x = c * main_axis->x;
    along.y = c * main_axis->y;
    along.z = c * main_axis->z;
    sum.x = side.x + along.x;
    sum.y = side.y + along.y;
    sum.z = side.z + along.z;
    result.x = *scale * sum.x;
    result.y = *scale * sum.y;
    result.z = *scale * sum.z;
    out->z = result.z;
    out->x = result.x;
    out->y = result.y;
    return out;
}

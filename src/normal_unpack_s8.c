/* normal_unpack_s8 0x186dd8: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Unpacks three signed bytes into a vector of floats, each times 1/128 (verified; the bytes are x y z in memory order). */
#include "bsp.h"

RwV3d *normal_unpack_s8(RwV3d *out, signed char *in)
{
    RwV3d v;

    v.x = (float)in[0] * 0.0078125f;
    v.y = (float)in[1] * 0.0078125f;
    v.z = (float)in[2] * 0.0078125f;
    *out = v;
    return out;
}

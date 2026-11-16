/* vec3_transform_many 0x1b94e8: byte for byte the original's (match_check.py: MATCH, 2026-11-12, the three outputs
 * built in accumulators column by column (the original's interleaved schedule), a signed `int n = count` (the
 * original's addiu v1,zero,-1 loop end) and the five locals pinned to the original's $f7, $f4, $f3, $f9 and $f8,
 * which its schedule depends on).
 * Count vectors (16 bytes apart) rotated by
 * the matrix's rows (no position): out = x right + y up + z at.
 * The three outputs are built in accumulators, one column at a time (all the
 * x terms, then y, then z): that is the original's interleaved schedule,
 * where a term of one output is computed while another's load is in flight.
 * The locals are pinned to the original's float registers ($f7, $f4, $f3,
 * $f9, $f8): the register allocator picks other ones, and in this small leaf
 * routine that choice alone decides the instruction order. */
#include "maths.h"

void vec3_transform_many(RwMatrix *m, float *out, float *in, unsigned int count)
{
    int n = count;              /* signed: the loop ends on addiu v1,zero,-1 */

    while (n-- != 0) {
        float x = in[0], z = in[2];
        float o0, o1, o2;
        register float y asm("$f7");
        register float rx asm("$f4");
        register float ry asm("$f3");
        register float ux asm("$f9");
        register float uy asm("$f8");

        y = in[1];
        rx = m->right.x;
        ry = m->right.y;
        ux = m->up.x;
        uy = m->up.y;
        o0 = x * rx;
        o1 = x * ry;
        o2 = x * m->right.z;
        o0 += y * ux;
        o1 += y * uy;
        o2 += y * m->up.z;
        o0 += z * m->at.x;
        o1 += z * m->at.y;
        o2 += z * m->at.z;
        out[0] = o0;
        out[1] = o1;
        out[2] = o2;
        in += 4;
        out += 4;
    }
}

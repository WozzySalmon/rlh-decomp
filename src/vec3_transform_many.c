/* vec3_transform_many 0x1b94e8: byte for byte the original's (match_check.py: MATCH, 2026-11-20, in plain C: the
 * three outputs built in accumulators column by column (the original's interleaved schedule), a signed `int n =
 * count` (the original's addiu v1,zero,-1 loop end), and the loop's locals declared and loaded in the order below,
 * which gives the original's float registers; it was a forced match before, with two locals pinned to $f3 and $f8).
 * Count vectors (16 bytes apart) rotated by
 * the matrix's rows (no position): out = x right + y up + z at.
 * The three outputs are built in accumulators, one column at a time (all the
 * x terms, then y, then z): that is the original's interleaved schedule,
 * where a term of one output is computed while another's load is in flight.
 * The register allocator takes the locals in their order of declaration, and in this small leaf routine that
 * choice alone decides the instruction order (found by trying orders, 2026-11-20). */
#include "maths.h"

void vec3_transform_many(RwMatrix *m, float *out, float *in, unsigned int count)
{
    int n = count;              /* signed: the loop ends on addiu v1,zero,-1 */

    while (n-- != 0) {
        float uy;
        float rx;
        float ry;
        float x = in[0], z = in[2];
        float y;
        float ux;
        float o0, o1, o2;

        rx = m->right.x;
        ux = m->up.x;
        ry = m->right.y;
        uy = m->up.y;
        y = in[1];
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

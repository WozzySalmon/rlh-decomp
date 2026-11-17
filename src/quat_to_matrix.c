/* quat_to_matrix 0x1b7a88: byte for byte the original's (match_check.py: MATCH, 2026-11-17, float register pins put y*s in the freed sum register; reusing xx for its diagonal term and sub matches the rest).
 * The rotation of quaternion (x, y, z, w) as a
 * matrix, scaled by 2 / |q|^2; the w column and the position zero, pos_w 1.0. */
#include "maths.h"

void quat_to_matrix(RwMatrix *out, float *quat)
{
    /* nudge: pin the float values to the original's registers; $f0 is freed
     * by the squared sum and reused by y * s. */
    register float x asm("$f4");
    float y;
    register float z asm("$f2");
    register float w asm("$f6");
    register float two asm("$f3");
    register float one asm("$f10");
    register float sum asm("$f0");
    register float s asm("$f3");
    register float xs asm("$f3");
    register float xy asm("$f4");
    register float ys asm("$f0");
    register float zs asm("$f1");
    register float xx asm("$f8");
    register float zz asm("$f2");
    float xz;
    register float wx asm("$f3");
    float yz;
    register float wy asm("$f6");
    register float yy asm("$f5");
    register float wz asm("$f11");
    register float d1 asm("$f12"); /* nudge: the diagonal sum in $f12 */
    float d2, d3;
    float *o = (float *)out;

    x = quat[0]; y = quat[1]; z = quat[2]; w = quat[3];
    two = 2.0f;
    one = 1.0f;
    sum = x * x + y * y + z * z + w * w;
    s = two / sum;
    zs = z * s;
    xz = x * zs;
    ys = y * s;
    xs = x * s;
    wz = w * zs;
    yy = y * ys;
    xx = x * xs;
    zz = z * zs;
    xy = x * ys;
    yz = y * zs;
    o[12] = 0.0f;
    o[15] = 1.0f;
    o[13] = 0.0f;
    o[14] = 0.0f;
    o[3] = 0.0f;
    o[7] = 0.0f;
    o[11] = 0.0f;
    d1 = xx + yy;
    wx = w * xs;
    o[1] = xy + wz;
    wy = w * ys;
    yy = yy + zz;
    o[2] = xz - wy;
    d2 = xz + wy;
    o[6] = yz + wx;
    xx = one - (xx + zz); /* nudge: reuse $f8 for the diagonal term and its sub */
    o[5] = xx;
    o[10] = one - d1;
    o[4] = xy - wz;
    o[9] = yz - wx;
    o[0] = one - yy;
    o[8] = d2;
}

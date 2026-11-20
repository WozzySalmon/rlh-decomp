/* quat_to_matrix 0x1b7a88: UNCHECKED (match_check.py: NO MATCH, 45 words differ, ours 57 words, original 57;
 * without the eight float pins every product and sum takes another register, and the schedule follows them;
 * 2026-11-20: was a forced match, its eight register pins dropped by the owner's rule of 2026-11-19). The forced
 * match's notes: remaining float pins keep the products in the original's registers; reusing xx for its diagonal
 * term and sub matches the rest.
 * The rotation of quaternion (x, y, z, w) as a
 * matrix, scaled by 2 / |q|^2; the w column and the position zero, pos_w 1.0. */
#include "maths.h"

void quat_to_matrix(RwMatrix *out, float *quat)
{
    float x;
    float y;
    float z;
    float w;
    float two;
    float one;
    float sum;
    float s;
    float xs;
    float xy;
    float ys;
    float zs;
    float xx;
    float zz;
    float xz;
    float wx;
    float yz;
    float wy;
    float yy;
    float wz;
    float d1;
    float d2;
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
    xx = one - (xx + zz);
    o[5] = xx;
    o[10] = one - d1;
    o[4] = xy - wz;
    o[9] = yz - wx;
    o[0] = one - yy;
    o[8] = d2;
}

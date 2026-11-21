/* quat_to_matrix 0x1b7a88: UNCHECKED (match_check.py: NO MATCH, 18 words differ, ours 57 words, original 57;
 * ys in $f5 and yy in $f0, the other way round in the target, shift the y products, the diagonal sums and the last
 * stores).
 * The rotation of quaternion (x, y, z, w) as a
 * matrix, scaled by 2 / |q|^2; the w column and the position zero, pos_w 1.0. */
#include "maths.h"

void quat_to_matrix(RwMatrix *out, float *quat)
{
    float x;
    float y;
    float z;
    float w;
    float sum;
    float s;
    float zs;
    float ys;
    float xx;
    float yy;
    float xz;
    float wz;
    float d1;
    float yz;
    float wy;
    float d2;
    float one;
    float *o = (float *)out;

    x = quat[0]; y = quat[1]; z = quat[2]; w = quat[3];
    one = 1.0f;
    sum = x * x + y * y + z * z + w * w;
    s = 2.0f / sum;
    zs = z * s;
    ys = y * s;
    s = x * s;
    z = z * zs;
    xx = x * s;
    yy = y * ys;
    xz = x * zs;
    wz = w * zs;
    d1 = xx + yy;
    s = w * s;
    y = y * zs;
    x = x * ys;
    xx = xx + z;
    w = w * ys;
    yy = yy + z;
    o[12] = 0.0f;
    o[15] = one;
    o[13] = 0.0f;
    o[14] = 0.0f;
    o[3] = 0.0f;
    o[7] = 0.0f;
    o[11] = 0.0f;
    o[1] = x + wz;
    o[2] = xz - w;
    o[6] = y + s;
    o[5] = one - xx;
    o[10] = one - d1;
    o[4] = x - wz;
    o[9] = y - s;
    o[0] = one - yy;
    o[8] = xz + w;
}

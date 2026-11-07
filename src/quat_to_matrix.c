/* quat_to_matrix 0x1b7a88: the rotation of quaternion (x, y, z, w) as a
 * matrix, scaled by 2 / |q|^2; the w column and the position zero, pos_w 1.0. */
#include "maths.h"

void quat_to_matrix(RwMatrix *out, float *quat)
{
    float x = quat[0], y = quat[1], z = quat[2], w = quat[3];
    float s = 2.0f / (x * x + y * y + z * z + w * w);
    float xs = x * s, ys = y * s, zs = z * s;
    float xx = x * xs, yy = y * ys, zz = z * zs;
    float xy = x * ys, xz = x * zs, yz = y * zs;
    float wx = w * xs, wy = w * ys, wz = w * zs;
    float *o = (float *)out;

    o[12] = 0.0f; o[13] = 0.0f; o[14] = 0.0f;
    o[3] = 0.0f; o[7] = 0.0f; o[11] = 0.0f;
    o[15] = 1.0f;
    o[4] = xy - wz;
    o[8] = xz + wy;
    o[9] = yz - wx;
    o[0] = 1.0f - (yy + zz);
    o[5] = 1.0f - (xx + zz);
    o[10] = 1.0f - (xx + yy);
    o[1] = xy + wz;
    o[2] = xz - wy;
    o[6] = yz + wx;
}

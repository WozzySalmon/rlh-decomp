/* quat_to_matrix 0x1b7a88: byte for byte the original's (match_check.py: MATCH, 2026-12-24, since it is the textbook
 * form: the nine products, the rows, then the zeros).
 * The rotation of quaternion (x, y, z, w) as a matrix, scaled by 2 / |q|^2; the w column and the position zero,
 * pos_w 1.0. */
#include "maths.h"

void quat_to_matrix(RwMatrix *out, float *quat)
{
    float x = quat[0], y = quat[1], z = quat[2], w = quat[3];
    float s, xs, ys, zs, wx, wy, wz, xx, xy, xz, yy, yz, zz;
    float *m = (float *)out;

    s = 2.0f / (x * x + y * y + z * z + w * w);
    xs = x * s;
    ys = y * s;
    zs = z * s;
    wx = w * xs;
    wy = w * ys;
    wz = w * zs;
    xx = x * xs;
    xy = x * ys;
    xz = x * zs;
    yy = y * ys;
    yz = y * zs;
    zz = z * zs;
    m[0] = 1.0f - (yy + zz);
    m[1] = xy + wz;
    m[2] = xz - wy;
    m[4] = xy - wz;
    m[5] = 1.0f - (xx + zz);
    m[6] = yz + wx;
    m[8] = xz + wy;
    m[9] = yz - wx;
    m[10] = 1.0f - (xx + yy);
    m[12] = 0.0f;
    m[13] = 0.0f;
    m[14] = 0.0f;
    m[3] = 0.0f;
    m[7] = 0.0f;
    m[11] = 0.0f;
    m[15] = 1.0f;
}

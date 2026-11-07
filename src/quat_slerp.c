/* quat_slerp 0x1b7e10: spherical interpolation of quaternions a and b by
 * t into out. The dot product picks the shorter arc (b negated when it is
 * below 0). When 1 - dot > 1e-6 the weights are sin((1-t) omega) / sin(omega)
 * and sin(t omega) / sin(omega), omega = acosf(dot clamped to [-1, 1]),
 * each sine from sin_table (omega * 2048 / 6.2831855 as a step); otherwise
 * the weights are 1 - t and t. Everything after the dot is in double
 * (soft-float), the result rounded to float. */
#include "maths.h"
#include "system.h"

void quat_slerp(float *a, float *b, float *out, float t)
{
    float bq[4];
    double d, w0, w1;
    int i;

    d = (double)(a[0] * b[0] + a[1] * b[1] + a[2] * b[2] + a[3] * b[3]);
    if (d < 0.0) {
        d = 0.0 - d;
        for (i = 0; i < 4; i++)
            bq[i] = -b[i];
    } else {
        for (i = 0; i < 4; i++)
            bq[i] = b[i];
    }
    if (1.0 - d > 1e-6) {
        double omega, sin_omega;

        if (d < -1.0)
            d = -1.0;
        else if (d > 1.0)
            d = 1.0;
        omega = (double)acosf(dptofp(d));
        sin_omega = (double)sin_table[(int)(omega * 2048.0 / 6.2831854820251465) & TURN_MASK];
        w0 = (double)sin_table[(int)((double)(1.0f - t) * omega * 2048.0 / 6.2831854820251465) & TURN_MASK] / sin_omega;
        w1 = (double)sin_table[(int)((double)t * omega * 2048.0 / 6.2831854820251465) & TURN_MASK] / sin_omega;
    } else {
        w0 = (double)(1.0f - t);
        w1 = (double)t;
    }
    for (i = 0; i < 4; i++)
        out[i] = (float)(w0 * (double)a[i] + w1 * (double)bq[i]);
}

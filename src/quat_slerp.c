/* quat_slerp 0x1b7e10: byte for byte the original's (match_check.py: MATCH, 2026-11-14, the sine-table index held
 * in one named int, reused for the three lookups, which keeps the table base's low part at its first use and the
 * call's argument moves in the original's order).
 * Spherical interpolation of quaternions a and b by t into out. The dot
 * product picks the shorter arc (b negated when it is below 0). When
 * 1 - dot > 1e-6 the weights are sin((1-t) omega) / sin(omega) and
 * sin(t omega) / sin(omega), omega = acosf(dot clamped to [-1, 1]),
 * each sine from sin_table (omega * 2048 / 6.2831855 as a step); otherwise
 * the weights are 1 - t and t. Everything after the dot is in double
 * (soft-float), the result rounded to float. */
#include "maths.h"
#include "system.h"

void quat_slerp(float *a, float *b, float *out, float t)
{
    float bq[4];
    double d, w0, w1, omega, sin_omega;
    int i;

    d = (double)(a[0] * b[0] + a[1] * b[1] + a[2] * b[2] + a[3] * b[3]);
    if (d < 0.0) {
        d = 0.0 - d;
        bq[0] = -b[0];
        bq[1] = -b[1];
        bq[2] = -b[2];
        bq[3] = -b[3];
    } else {
        bq[0] = b[0];
        bq[1] = b[1];
        bq[2] = b[2];
        bq[3] = b[3];
    }
    if (1.0 - d > 1e-6) {
        double c;

        if (d < -1.0)
            c = -1.0;
        else if (d > 1.0)
            c = 1.0;
        else
            c = d;
        omega = (double)acosf(dptofp(c));
        i = (int)(omega * 2048.0 / 6.2831854820251465) & TURN_MASK;
        sin_omega = (double)sin_table[i];
        i = (int)((double)(1.0f - t) * omega * 2048.0 / 6.2831854820251465) & TURN_MASK;
        w0 = (double)sin_table[i] / sin_omega;
        i = (int)((double)t * omega * 2048.0 / 6.2831854820251465) & TURN_MASK;
        w1 = (double)sin_table[i] / sin_omega;
    } else {
        w0 = (double)(1.0f - t);
        w1 = (double)t;
    }
    out[0] = (float)(w0 * a[0] + w1 * bq[0]);
    out[1] = (float)(w0 * a[1] + w1 * bq[1]);
    out[2] = (float)(w0 * a[2] + w1 * bq[2]);
    out[3] = (float)(w0 * a[3] + w1 * bq[3]);
}

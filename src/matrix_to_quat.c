/* matrix_to_quat 0x1b7b70: byte for byte the original's (match_check.py: MATCH, 2026-11-14, since a float (*m)[4]
 * was not it: flat m[i + i*4] indices with explicit i4/j4/k4 products, sqrtf in place of fpu_sqrt, and the
 * reciprocal reusing s).
 * The quaternion (x, y, z, w) of the rotation
 * in the matrix's 4x4 floats, m[0..15]. Trace positive: the usual
 * w-first form; else the largest diagonal entry picks the axis i (j, k
 * follow it in quat_next_axis). Roots by the FPU's sqrt.s, which this
 * compiler inlines sqrtf into (verified: body_collide_walls). */
#include "maths.h"
#include "system.h"

void matrix_to_quat(RwMatrix *matrix, float *quat)
{
    float *m = (float *)matrix;
    float trace = m[0] + m[5] + m[10];
    float s;

    if ((double)trace > 0.0) {
        s = sqrtf(trace + 1.0f);
        quat[3] = s * 0.5f;
        s = 0.5f / s;
        quat[0] = (m[6] - m[9]) * s;
        quat[1] = (m[8] - m[2]) * s;
        quat[2] = (m[1] - m[4]) * s;
    } else {
        int i = 0, j, k;
        int i4, j4, k4;

        if (m[5] > m[0])
            i = 1;
        i4 = i * 4;
        if (m[i + i4] < m[10])
            i = 2;
        i4 = i * 4;
        j = quat_next_axis[i];
        k = quat_next_axis[j];
        j4 = j * 4;
        k4 = k * 4;
        s = sqrtf((m[i + i4] - (m[j + j4] + m[k + k4])) + 1.0f);
        quat[i] = s * 0.5f;
        s = 0.5f / s;
        quat[3] = (m[k + j4] - m[j + k4]) * s;
        quat[j] = (m[j + i4] + m[i + j4]) * s;
        quat[k] = (m[k + i4] + m[i + k4]) * s;
    }
}

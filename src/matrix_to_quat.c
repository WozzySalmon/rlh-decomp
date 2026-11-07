/* matrix_to_quat 0x1b7b70: the quaternion (x, y, z, w) of the rotation
 * in the matrix's 4x4 floats. Trace positive: the usual w-first form;
 * else the largest diagonal entry picks the axis i (j, k follow it in
 * quat_next_axis). Roots by the FPU's sqrt.s (fpu_sqrt). */
#include "maths.h"
#include "system.h"

void matrix_to_quat(RwMatrix *matrix, float *quat)
{
    float *m = (float *)matrix;
    float trace = m[0] + m[5] + m[10];
    float s, t;

    if ((double)trace > 0.0) {
        s = fpu_sqrt(trace + 1.0f);
        quat[3] = s * 0.5f;
        t = 0.5f / s;
        quat[0] = (m[6] - m[9]) * t;
        quat[1] = (m[8] - m[2]) * t;
        quat[2] = (m[1] - m[4]) * t;
    } else {
        int i = 0, j, k;

        if (m[0] < m[5])
            i = 1;
        if (m[i * 5] < m[10])
            i = 2;
        j = quat_next_axis[i];
        k = quat_next_axis[j];
        s = fpu_sqrt((m[i * 5] - (m[j * 5] + m[k * 5])) + 1.0f);
        quat[i] = s * 0.5f;
        t = 0.5f / s;
        quat[3] = (m[k + 4 * j] - m[j + 4 * k]) * t;
        quat[j] = (m[j + 4 * i] + m[i + 4 * j]) * t;
        quat[k] = (m[k + 4 * i] + m[i + 4 * k]) * t;
    }
}

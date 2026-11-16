/* vec2_rotate_toward 0x1e1fb8: turns v about y toward the direction of target (both flattened to xz and normalised
 * on VU0) by at most max_angle; returns the signed angle turned. */
#include "water.h"

/* vrsqrt on VU0: v scaled by 1/sqrt(x*x+y*y+z*z) (verified). */
static void vu0_normalize_rsqrt(float *v)
{
    float t[4] __attribute__((aligned(16)));

    t[0] = v[0]; t[1] = v[1]; t[2] = v[2];
    __asm__ __volatile__(
        "lqc2 $vf5, %0\n\t"
        "vmul.xyz $vf4, $vf5, $vf5\n\t"
        "vaddy.x $vf4, $vf4, $vf4\n\t"
        "vaddz.x $vf4, $vf4, $vf4\n\t"
        "vrsqrt Q, $vf0w, $vf4x\n\t"
        "vwaitq\n\t"
        "vmulq.xyz $vf5, $vf5, Q\n\t"
        "vnop\n\t"
        "sqc2 $vf5, %0"
        : "+m"(t));
    v[0] = t[0]; v[1] = t[1]; v[2] = t[2];
}

float vec2_rotate_toward(RwV3d *v, RwV3d *target, float max_angle)
{
    float a[3], b[3], cross_y, angle, sign, turn, s, c;
    int index;
    float x, y, z;

    a[0] = v->x; a[1] = 0.0f; a[2] = v->z;
    b[0] = target->x; b[1] = 0.0f; b[2] = target->z;
    vu0_normalize_rsqrt(a);
    vu0_normalize_rsqrt(b);
    cross_y = -(a[0] * b[2] - b[0] * a[2]);
    sign = (0.0f <= cross_y) ? 1.0f : -1.0f;
    angle = vec3_angle_between((RwV3d *)a, (RwV3d *)b);
    if (angle < max_angle) {
        v->x = b[0];
        v->z = b[2];
        v->y = b[1];
        return angle * sign;
    }
    turn = sign * max_angle;
    index = (int)(turn * 2048.0f / 6.2831855f) & TURN_MASK;
    s = sin_table[index];
    c = cos_table[index];
    x = c * a[0] + s * a[2];
    y = c * a[1] + s * 0.0f;
    z = c * a[2] + s * -a[0];
    v->z = z;
    v->y = y;
    v->x = x;
    return turn;
}

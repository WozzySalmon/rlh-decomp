/* vec2_rotate_toward 0x1e1fb8: probe */
#include "water.h"

#define NORMALISE(p) \
    __asm__ __volatile__( \
        "lqc2 $vf5, 0(%0)\n\t" \
        "vmul.xyz $vf4, $vf5, $vf5\n\t" \
        "vaddy.x $vf4, $vf4, $vf4\n\t" \
        "vaddz.x $vf4, $vf4, $vf4\n\t" \
        "vrsqrt Q, $vf0w, $vf4x\n\t" \
        "vwaitq\n\t" \
        "vmulq.xyz $vf5, $vf5, Q\n\t" \
        "vnop\n\t" \
        "sqc2 $vf5, 0(%0)" \
        : : "r"(pa) : "memory")

float vec2_rotate_toward(RwV3d *v, RwV3d *target, float max_angle)
{
    RwV3d a, b;
    union { float f[4]; RwV3d v; } t __attribute__((aligned(16)));
    RwV3d ca, sv, perp;
    float *pa;
    float angle, sign, turn, s, c;
    int index;
    register float ax asm("$f7");
    register float az asm("$f2");
    register float nx asm("$f6");

    __asm__("" : "=r"(pa) : "0"(t.f));
    a.x = v->x; a.y = 0.0f; a.z = v->z;
    b.x = target->x; b.y = target->y; b.z = target->z;
    t.f[0] = a.x; pa[1] = a.y; pa[2] = a.z;
    NORMALISE(pa);
    a.x = t.f[0]; a.y = pa[1]; a.z = pa[2];
    b.y = 0.0f;
    t.f[0] = b.x; pa[1] = b.y; pa[2] = b.z;
    NORMALISE(pa);
    b.x = t.f[0]; b.y = pa[1]; b.z = pa[2];
    t.v.x = a.y * b.z - b.y * a.z;
    t.v.y = -(a.x * b.z - b.x * a.z);
    t.v.z = a.x * b.y - b.x * a.y;
    sign = (0.0f <= t.v.y) ? 1.0f : -1.0f;
    angle = vec3_angle_between(&a, &b);
    if (angle < max_angle) {
        v->x = b.x;
        v->y = b.y;
        v->z = b.z;
        return angle * sign;
    }
    turn = sign * max_angle;
    index = (int)(turn * 2048.0f / 6.2831855f) & TURN_MASK;
    c = cos_table[index];
    s = sin_table[index];
    ax = a.x; az = a.z; a.y = a.y; nx = -a.x;
    perp.x = az; perp.y = 0.0f; perp.z = nx;
    ca.x = c * ax;
    sv.z = s * perp.z;
    sv.y = s * perp.y;
    sv.x = s * perp.x;
    ca.y = c * a.y;
    ca.z = c * az;
    t.v.x = ca.x + sv.x;
    t.v.y = ca.y + sv.y;
    t.v.z = ca.z + sv.z;
    v->z = t.v.z;
    v->y = t.v.y;
    v->x = t.v.x;
    return turn;
}

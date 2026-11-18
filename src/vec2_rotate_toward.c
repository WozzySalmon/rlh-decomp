/* vec2_rotate_toward 0x1e1fb8: byte for byte the original's (match_check.py: MATCH, 2026-11-16, since the VU0
 * buffer goes through a plain pointer local (not an empty asm pin, which let a.y's store schedule above the
 * max_angle copy) and the last block fills perp after the ca products, with c loaded before s and no register
 * pins: that put every product and sum in the original's register and order).
 * Turns v about y toward the direction of target (both flattened to xz and normalised
 * on VU0) by at most max_angle; returns the signed angle turned. When the target's flat direction lies within
 * max_angle of v's, v takes that direction and the result is the angle times the sign; else v is turned by
 * sign * max_angle through the 2048-step sin/cos tables, the sign taken from the y of the flattened cross product
 * (verified from the original's words).
 *
 * The original keeps all of its vectors in the frame: the flattened copies a and b, the 16 bytes at t the VU0
 * normalise works on (lqc2/sqc2 0(v0) with v0 = its address), and the last block's quarter-turn copy perp with the
 * cos and sin products ca and sv. The cross product's x and z, all of perp, ca and sv, and b.y before it is zeroed
 * are stored and never read again; the original writes them anyway (verified: its words store all of them; that
 * nothing reads them is inferred). */
#include "water.h"

/* The unit vector of a 16-byte vector buffer on VU0: lqc2, vmul, vaddy/vaddz, vrsqrt, vmulq, sqc2, in place
 * (verified: the original's nine words, twice). */
static __inline__ void vu0_normalize_rsqrt(float *v)
{
    __asm__ __volatile__(
        "lqc2 $vf5, 0(%0)\n\t"
        "vmul.xyz $vf4, $vf5, $vf5\n\t"
        "vaddy.x $vf4, $vf4, $vf4\n\t"
        "vaddz.x $vf4, $vf4, $vf4\n\t"
        "vrsqrt Q, $vf0w, $vf4x\n\t"
        "vwaitq\n\t"
        "vmulq.xyz $vf5, $vf5, Q\n\t"
        "vnop\n\t"
        "sqc2 $vf5, 0(%0)"
        : : "r"(v) : "memory");
}

float vec2_rotate_toward(RwV3d *v, RwV3d *target, float max_angle)
{
    RwV3d a, b;
    RwV3d t __attribute__((aligned(16)));   /* the VU0 buffer; the cross product and the turned vector land in it */
    RwV3d ca, sv, perp;
    float *pa;
    float angle, sign, turn, s, c;
    int index;

    /* The buffer is reached through a pointer local: the original materialises its address once (addiu v0,sp,32)
     * and reaches most of it through that register, a few accesses folded into sp offsets (verified: its words). */
    pa = (float *)&t;
    a.x = v->x; a.y = 0.0f; a.z = v->z;
    b.x = target->x; b.y = target->y; b.z = target->z;
    pa[0] = a.x; pa[1] = a.y; pa[2] = a.z;
    vu0_normalize_rsqrt(pa);
    a.x = pa[0]; a.y = pa[1]; a.z = pa[2];
    b.y = 0.0f;                             /* the original stores target->y first and zeroes it here (verified) */
    pa[0] = b.x; pa[1] = b.y; pa[2] = b.z;
    vu0_normalize_rsqrt(pa);
    b.x = pa[0]; b.y = pa[1]; b.z = pa[2];
    t.x = a.y * b.z - b.y * a.z;
    t.y = -(a.x * b.z - b.x * a.z);
    t.z = a.x * b.y - b.x * a.y;
    sign = (0.0f <= t.y) ? 1.0f : -1.0f;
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
    ca.x = c * a.x;
    ca.y = c * a.y;
    ca.z = c * a.z;
    perp.x = a.z; perp.y = 0.0f; perp.z = -a.x;
    sv.x = s * perp.x;
    sv.y = s * perp.y;
    sv.z = s * perp.z;
    t.x = ca.x + sv.x;
    t.y = ca.y + sv.y;
    t.z = ca.z + sv.z;
    v->z = t.z;
    v->y = t.y;
    v->x = t.x;
    return turn;
}

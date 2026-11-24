/* anim_compressed_key_interpolate 0x1d2578: UNCHECKED (match_check.py: NO MATCH, 58 words differ, ours 126 words,
 * original 125; the C branch for the dot-sign negate adds a .p2align 3 nop at +0x13c, b's halfword cycle shifts by
 * one register, and q0/q1 swap v0/v1).
 * Blends two compressed keys at time `t` on VU0 (shorter arc, quaternion normalised) and packs the result with the
 * time into `out`. */
#include "animkey.h"

void anim_compressed_key_interpolate(CompressedKey *out, CompressedKey *a, CompressedKey *b, float t)
{
    int v[24] __attribute__((aligned(16)));
    int flag;
    float ta, tb;
    float f16, f17, f20, f21;
    int qa0, qa1, qa2, qa3, qa4, qa5, qa6;
    int qb0, qb1, qb2, qb3, qb4, qb5, qb6;

    /* nudge: pipelined loads with DEBUG_STUB() barriers interleave each lh with the prior sw
     * (same shape as anim_compressed_key_to_matrix). */
    qa0 = a->quat[0];
    qa1 = a->quat[1];
    v[0] = qa0;
    DEBUG_STUB();
    f16 = 1.0f / 16384.0f;
    qa2 = a->quat[2];
    v[1] = qa1;
    DEBUG_STUB();
    qa3 = a->quat[3];
    v[2] = qa2;
    DEBUG_STUB();
    qa4 = a->trans[0];
    v[3] = qa3;
    DEBUG_STUB();
    qa5 = a->trans[1];
    v[4] = qa4;
    DEBUG_STUB();
    qa6 = a->trans[2];
    v[5] = qa5;
    DEBUG_STUB();
    ta = a->time;
    v[6] = qa6;
    DEBUG_STUB();
    qb0 = b->quat[0];
    *(float *)&v[7] = ta;
    DEBUG_STUB();
    f17 = 1.0f / 1024.0f;
    qb1 = b->quat[1];
    v[8] = qb0;
    DEBUG_STUB();
    qb2 = b->quat[2];
    v[9] = qb1;
    DEBUG_STUB();
    qb3 = b->quat[3];
    v[10] = qb2;
    DEBUG_STUB();
    qb4 = b->trans[0];
    v[11] = qb3;
    DEBUG_STUB();
    qb5 = b->trans[1];
    v[12] = qb4;
    DEBUG_STUB();
    qb6 = b->trans[2];
    v[13] = qb5;
    DEBUG_STUB();
    tb = b->time;
    v[14] = qb6;
    DEBUG_STUB();
    *(float *)&v[15] = tb;
    *(float *)&v[16] = f16;
    *(float *)&v[17] = f17;
    v[18] = 0;
    DEBUG_STUB();
    f20 = 16384.0f;
    *(float *)&v[19] = t;
    DEBUG_STUB();
    f21 = 1024.0f;
    *(float *)&v[20] = f20;
    *(float *)&v[21] = f21;
    v[22] = 0;
    v[23] = 0;
    __asm__ __volatile__(
        ".set push\n\t.set noreorder\n\t"
        "lqc2 $vf1, 0(%1)\n\t"
        "lqc2 $vf3, 32(%1)\n\t"
        "lqc2 $vf10, 64(%1)\n\t"
        "lqc2 $vf2, 16(%1)\n\t"
        "vitof0.xyzw $vf1, $vf1\n\t"
        "vitof0.xyzw $vf3, $vf3\n\t"
        "lqc2 $vf4, 48(%1)\n\t"
        "lqc2 $vf11, 80(%1)\n\t"
        "vmulx.xyzw $vf1, $vf1, $vf10\n\t"
        "vmulx.xyzw $vf3, $vf3, $vf10\n\t"
        "vsub.w $vf5, $vf10, $vf2\n\t"
        "vsub.w $vf6, $vf4, $vf2\n\t"
        "vaddw.xyzw $vf31, $vf0, $vf0\n\t"
        "vmul.xyzw $vf7, $vf1, $vf3\n\t"
        "vitof0.xyz $vf2, $vf2\n\t"
        "vitof0.xyz $vf4, $vf4\n\t"
        "vdiv Q, $vf5w, $vf6w\n\t"
        "vadday.x ACC, $vf7, $vf7\n\t"
        "vmaddaz.x ACC, $vf31, $vf7\n\t"
        "vmaddw.x $vf8, $vf31, $vf7\n\t"
        "vmuly.xyz $vf2, $vf2, $vf10\n\t"
        "vmuly.xyz $vf4, $vf4, $vf10\n\t"
        "vsub.xyzw $vf30, $vf30, $vf30\n\t"
        "vnop\n\t"
        "cfc2 %0, $vi17\n\t"
        ".set pop"
        : "=r"(flag) : "r"(v) : "memory");
    if (flag & 0x80)
        __asm__ __volatile__("vsub.xyzw $vf3, $vf30, $vf3");
    __asm__ __volatile__(
        ".set push\n\t.set noreorder\n\t"
        "vaddax.xyzw ACC, $vf1, $vf0\n\t"
        "vmaddaq.xyzw ACC, $vf3, Q\n\t"
        "vmsubq.xyzw $vf5, $vf1, Q\n\t"
        "vsub.xyzw $vf9, $vf4, $vf2\n\t"
        "vnop\n\t"
        "vnop\n\t"
        "vmul.xyzw $vf7, $vf5, $vf5\n\t"
        "vadda.xyzw ACC, $vf2, $vf0\n\t"
        "vmaddq.xyzw $vf6, $vf9, Q\n\t"
        "vnop\n\t"
        "vadday.x ACC, $vf7, $vf7\n\t"
        "vmaddaz.x ACC, $vf31, $vf7\n\t"
        "vmaddw.x $vf7, $vf31, $vf7\n\t"
        "vmuly.xyzw $vf6, $vf6, $vf11\n\t"
        "vnop\n\t"
        "vnop\n\t"
        "vrsqrt Q, $vf0w, $vf7x\n\t"
        "vmulx.xyzw $vf5, $vf5, $vf11\n\t"
        "vftoi0.xyzw $vf6, $vf6\n\t"
        "vwaitq\n\t"
        "vmulq.xyzw $vf5, $vf5, Q\n\t"
        "sqc2 $vf6, 16(%0)\n\t"
        "vnop\n\t"
        "vnop\n\t"
        "vftoi0.xyzw $vf5, $vf5\n\t"
        "vnop\n\t"
        "vnop\n\t"
        "vnop\n\t"
        "sqc2 $vf5, 0(%0)\n\t"
        ".set pop"
        : : "r"(v) : "memory");

    {
        int q0, q1, q2, q3, q4, q5, q6;
        q0 = v[0]; q1 = v[1]; q2 = v[2]; q3 = v[3]; q4 = v[4]; q5 = v[5]; q6 = v[6];
        out->time = t;
        out->quat[0] = q0; DEBUG_STUB();
        out->quat[1] = q1; DEBUG_STUB();
        out->quat[2] = q2; DEBUG_STUB();
        out->quat[3] = q3; DEBUG_STUB();
        out->trans[0] = q4; DEBUG_STUB();
        out->trans[1] = q5; DEBUG_STUB();
        out->trans[2] = q6;
    }
}
